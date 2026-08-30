#include "Network/Session/Session.hpp"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Protocol/Packets/Status/StatusPackets.hpp"
#include "Network/Protocol/Packets/Login/LoginPackets.hpp"
#include "Network/Protocol/Packets/Configuration/ConfigPackets.hpp"
#include "Network/Protocol/PacketRegistry/PacketIds.hpp"
#include "Network/Handlers/Handlers.hpp"
#include "Service/ServiceContainer.hpp"
#include "Logger/Logger.hpp"


Session::Session(asio::ip::tcp::socket socket, WorldManager& worldManager)
	: socket_(std::move(socket)),
	  state_(SessionState::HANDSHAKE),
	  keepAliveTimer(this->socket_.get_executor()),
	  keepAliveTimeoutTimer(this->socket_.get_executor()),
	  worldManager_(worldManager)
{
	std::error_code ec;
	const auto endpoint = socket_.remote_endpoint(ec);

	if (!ec) {
		internetProtocolAddress_ = endpoint.address().to_string();
		sourcePort_ = endpoint.port();
		Logger::logDebug("New Client connected from: " + internetProtocolAddress_, "Session");
	}
	else {
		Logger::logDebug("New Client connected", "Session");
	}

	id_ = ServiceContainer::getSessionIdManager().getId();
}

void Session::start() {
	doRead();
}

void Session::doRead() {
	auto self(shared_from_this());

	socket_.async_read_some(
		asio::buffer(tempRxArray_),
		[this, self](std::error_code ec, std::size_t bytesTransferred) {
			if (!ec) {
				rxStreamBuffer_.insert(
					rxStreamBuffer_.end(),
					tempRxArray_.begin(),
					tempRxArray_.begin() + bytesTransferred
				);

				processStreambuffer();

				doRead();
			}
			else {
				onDisconnect();
			}
		}
	);
}

void Session::onDisconnect() {
	if (disconnected_) {
		return;
	}

	keepAliveTimer.cancel();

	disconnected_ = true;
	sendQueue_.clear();

	if (state_ == SessionState::PLAY && player_ != nullptr) {
		const uint32_t entityId = player_->getEntityId();

		getWorldManager().savePlayer(player_);
		player_->getWorld()->removePlayer(entityId);

		player_ = nullptr;
	}

	std::error_code ignored;

	socket_.cancel(ignored);
	socket_.shutdown(
		asio::ip::tcp::socket::shutdown_both,
		ignored
	);
	socket_.close(ignored);

	if (state_ != SessionState::STATUS) {
		Logger::logInfo(playerName_ + " lost connection: Disconnected", "Network");
	}

	if (state_ == SessionState::PLAY) {
		Logger::logInfo(playerName_ + " left the game", "Network");
	}
}

void Session::processStreambuffer() {
	while (!rxStreamBuffer_.empty()) {
		size_t bytesReadForLength = 0;
		int32_t packetLength = readVarIntFromBuffer(rxStreamBuffer_, bytesReadForLength);

		if (packetLength < 0) {
			break;
		}

		if (rxStreamBuffer_.size() < bytesReadForLength + packetLength) {
			break;
		}

		std::vector<uint8_t> packetData(
			rxStreamBuffer_.begin() + bytesReadForLength,
			rxStreamBuffer_.begin() + bytesReadForLength + packetLength
		);

		rxStreamBuffer_.erase(
			rxStreamBuffer_.begin(),
			rxStreamBuffer_.begin() + bytesReadForLength + packetLength
		);

		ServiceContainer::getPacketDispatcher().dispatch(shared_from_this(), packetData);
	}
}

int32_t Session::readVarIntFromBuffer(const std::vector<uint8_t>& buf, size_t& bytesRead) {
	uint32_t result = 0;
	size_t shift = 0;
	bytesRead = 0;

	for (uint8_t byte : buf) {
		bytesRead++;
		result |= static_cast<uint32_t>(byte & 0x7F) << shift;

		if ((byte & 0x80) == 0) {
			return static_cast<int32_t>(result);
		}

		shift += 7;

		if (shift >= 35) {
			return -1;
		}
	}

	return -1;
}

void Session::startKeepAliveTimer() {
	keepAliveTimer.expires_after(
		std::chrono::seconds(15)
	);

	auto self = shared_from_this();

	keepAliveTimer.async_wait(
		[self](const std::error_code& error) {
			if (error == asio::error::operation_aborted) {
				return;
			}

			if (error) {
				Logger::logError("Timer error: " + error.message(), "Session");
				return;
			}

			if (self->getSessionState() != SessionState::PLAY) {
				return;
			}

			self->sendKeepAlive();
		}
	);
}

void Session::startkeepAliveTimeoutTimer() {
	keepAliveTimeoutTimer.expires_after(
		std::chrono::seconds(30)
	);

	auto self = shared_from_this();

	keepAliveTimeoutTimer.async_wait(
		[self](const std::error_code& error) {
			if (error == asio::error::operation_aborted) {
				return;
			}

			if (error) {
				Logger::logError("Timeout Timer Error: " + error.message(), "Session");
				return;
			}

			Logger::logWarn("Client Response Timed Out", "Session");
			self->onDisconnect();
		}
	);
}

void Session::sendKeepAlive() {
	PacketWriter writer;

	lastKeepAliveId = std::chrono::steady_clock::now().time_since_epoch().count();

	writer.writeLong(lastKeepAliveId);

	sendPacket(writer.build(ClientboundPlayPacket::KEEP_ALIVE));

	startkeepAliveTimeoutTimer();
}

int64_t Session::getLastKeepAliveId() {
	return lastKeepAliveId;
}

void Session::onKeepAliveResponse() {
	std::error_code error;
	keepAliveTimeoutTimer.cancel(error);

	startKeepAliveTimer();
}

SessionState Session::getSessionState() {
	return state_;
}

void Session::setSessionState(SessionState state) {
	state_ = state;
}

void Session::sendPacket(
	std::shared_ptr<std::vector<uint8_t>> packet
) {
	if (!packet || packet->empty()) {
		return;
	}

	auto self = shared_from_this();

	asio::post(
		socket_.get_executor(),
		[this, self, packet = std::move(packet)]() mutable {
			if (disconnected_) {
				return;
			}

			const bool writeInProgress =
				!sendQueue_.empty();

			sendQueue_.push_back(std::move(packet));

			if (!writeInProgress) {
				writeNext();
			}
		}
	);
}

void Session::writeNext() {
	if (disconnected_ || sendQueue_.empty()) {
		return;
	}

	auto self = shared_from_this();
	auto packet = sendQueue_.front();

	asio::async_write(
		socket_,
		asio::buffer(*packet),
		[this, self, packet](
			const std::error_code& ec,
			std::size_t bytesTransferred
			) {
				if (ec) {
					Logger::logError("Write error: " + ec.message(), "Session");

					onDisconnect();
					return;
				}

				Logger::logDebug("async_write completed: " + std::to_string(bytesTransferred) + "/" + std::to_string(packet->size()) + " bytes", "Session");

				if (sendQueue_.empty() ||
					sendQueue_.front() != packet) {
					Logger::logError("Invalid send queue state", "Session");

					onDisconnect();
					return;
				}

				sendQueue_.pop_front();

				if (!sendQueue_.empty()) {
					writeNext();
				}
		}
	);
}

WorldManager& Session::getWorldManager() {
	return worldManager_;
}

void Session::setPlayer(Player* player) {
	player_ = player;
}

Player* Session::getPlayer() {
	return player_;
}