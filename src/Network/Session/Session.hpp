#pragma once

#include "Common.h"
#include "Network/Handlers/Handlers.hpp"
#include "World/WorldManager/WorldManager.hpp"
#include "asio.hpp"

class PacketReader;

struct TemporaryPlayerInformation {
	std::string name;
	std::array<uint8_t, 16> uuid;
	int8_t viewDistance;
};

class Session : public std::enable_shared_from_this<Session> {
public:
	explicit Session(asio::ip::tcp::socket socket, WorldManager& worldManager);

	void start();

	void sendPacket(std::shared_ptr<std::vector<uint8_t>> packet);
	void onDisconnect();

	SessionState getSessionState();
	void setSessionState(SessionState state);

	void startKeepAliveTimer();
	void startkeepAliveTimeoutTimer();
	void sendKeepAlive();
	int64_t getLastKeepAliveId();
	void onKeepAliveResponse();

	WorldManager& getWorldManager();

	TemporaryPlayerInformation playerInfo;

	void setPlayer(Player* player);
	Player* getPlayer();

	std::string getIpAddress() {
		return internetProtocolAddress_;
	}

	uint16_t getSourcePort() {
		return sourcePort_;
	}

	void setPlayerName(const std::string name) {
		playerName_ = name;
	}

private:
	void doRead();

	void processStreambuffer();
	int32_t readVarIntFromBuffer(const std::vector<uint8_t>& buf, size_t& bytesRead);

private:
	asio::ip::tcp::socket socket_;
	SessionState state_ = SessionState::HANDSHAKE;

	std::vector<uint8_t> rxStreamBuffer_;
	std::array<uint8_t, 4096> tempRxArray_{};

	std::deque<
		std::shared_ptr<std::vector<uint8_t>>
	> sendQueue_;

	void writeNext();

	bool disconnected_ = false;

	asio::steady_timer keepAliveTimer;
	asio::steady_timer keepAliveTimeoutTimer;

	int64_t lastKeepAliveId = 0;

	WorldManager& worldManager_;

	Player* player_ = nullptr;
	std::string playerName_;

	std::string internetProtocolAddress_;
	uint16_t sourcePort_ = 12345;

	uint64_t id_ = 0;
};