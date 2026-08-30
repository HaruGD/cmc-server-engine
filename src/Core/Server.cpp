#include "Server.hpp"
#include "Service/ServiceContainer.hpp"
#include "Logger/Logger.hpp"
#include "Network/Session/Session.hpp"
#include "Block/BlockLoader.hpp"
#include "Item/ItemLoader.hpp"
#include "Config/ServerConfigLoader.hpp"

Server::Server() : acceptor_(ioContext_), tickTimer_(ioContext_), worldManager_() {}

WorldManager& Server::getWorldManager() noexcept {
	return worldManager_;
}

const WorldManager& Server::getWorldManager() const noexcept {
	return worldManager_;
}

bool Server::initialize() {
	std::error_code ec;

	const tcp::endpoint endpoint(
		tcp::v4(),
		ServiceContainer::getServerConfig().serverPort
	);

	acceptor_.open(endpoint.protocol(), ec);
	if (ec) {
		Logger::logError(
			"Failed to open acceptor: " + ec.message(),
			"Server"
		);
		return false;
	}

	acceptor_.set_option(
		tcp::acceptor::reuse_address(true),
		ec
	);

	if (ec) {
		Logger::logError(
			"Failed to set acceptor option: " + ec.message(),
			"Server"
		);
		return false;
	}

	acceptor_.bind(endpoint, ec);
	if (ec) {
		Logger::logError(
			"Failed to bind port " +
			std::to_string(ServiceContainer::getServerConfig().serverPort) +
			": " +
			ec.message(),
			"Server"
		);

		acceptor_.close();
		return false;
	}

	acceptor_.listen(
		asio::socket_base::max_connections,
		ec
	);

	if (ec) {
		Logger::logError(
			"Failed to listen: " + ec.message(),
			"Server"
		);

		acceptor_.close();
		return false;
	}

	World* overworld =
		worldManager_.createWorld("overworld");

	if (overworld == nullptr) {
		return false;
	}

	if (!worldManager_.setDefaultWorld("overworld")) {
		return false;
	}

	running_ = true;

	//std::this_thread::sleep_for(std::chrono::seconds(3));

	Logger::logInfo("Loading blocks...", "Server");
	BlockLoader::load(ServiceContainer::getBlockRegistry(), "data/blocks.json");

	Logger::logInfo("Loading items...", "Server");
	ItemLoader::load(ServiceContainer::getItemRegistry(), "data/registries.json");

	{
		Logger::logInfo("Loading entities...", "Server");

		const auto& registry = JsonLoader::loadJson("data/registries.json");
		ServiceContainer::getEntityTypeRegistry().initialize(registry);
	}

	{
		Logger::logInfo("Loading packets...", "Server");

		const auto& registry = JsonLoader::loadJson("data/packets.json");
		ServiceContainer::getPacketRegistry().initialize(registry);
	}

	Logger::logInfo("Loading properties...", "Server");
	ServerConfigLoader::loadConfig(ServiceContainer::getServerConfig());

	startTickLoop();

	doAccept();

	Logger::logInfo(
		"Minecraft server has been initialized.",
		"Server"
	);

	ServiceContainer::getServerConsole().init(this);
	ServiceContainer::getServerConsole().start();

	return true;
}

void Server::run() {
	try {
		Logger::logInfo("Starting minecraft server version " + ServiceContainer::getServerConfig().version, "Server");
		ioContext_.run();
	}
	catch (const std::exception& exception) {
		Logger::logError(
			"Server runtime error: " +
			std::string(exception.what()),
			"Server"
		);
	}
}

void Server::shutdown() {
	if (!running_) {
		return;
	}

	running_ = false;

	auto worlds = worldManager_.getWorlds();

	for (auto* world : worlds) {
		auto players = world->getPlayers();

		for (auto* player : players) {
			player->getSession()->onDisconnect();
		}
	}

	std::error_code ec;

	tickTimer_.cancel(ec);
	acceptor_.cancel(ec);
	acceptor_.close(ec);

	worldManager_.clear();
	ioContext_.stop();

	ServiceContainer::getServerConsole().stop();

	Logger::logInfo(
		"Minecraft Server has stopped.",
		"Server"
	);
}

void Server::doAccept() {
	acceptor_.async_accept(
		[this](std::error_code ec, tcp::socket socket) {
			if (!ec) {
				std::make_shared<Session>(std::move(socket), worldManager_)->start();
			}
			else if (ec != asio::error::operation_aborted && acceptor_.is_open()) {
				Logger::logError(
					"Accept error: " + ec.message(),
					"Server"
				);
			}

			if (acceptor_.is_open()) {
				doAccept();
			}
		}
	);
}

void Server::startTickLoop() {
	const auto tickInterval =
		std::chrono::milliseconds(
			ServiceContainer::getServerConfig().msPerTick
		);

	nextTickTime_ =
		std::chrono::steady_clock::now() +
		tickInterval;

	scheduleNextTick();
}

void Server::scheduleNextTick() {
	if (!running_) {
		return;
	}

	tickTimer_.expires_at(nextTickTime_);

	tickTimer_.async_wait(
		[this](const std::error_code& ec) {
			if (ec == asio::error::operation_aborted) {
				return;
			}

			if (ec) {
				Logger::logError(
					"Tick timer error: " + ec.message(),
					"Server"
				);
				return;
			}
			tick();

			const auto tickInterval =
				std::chrono::milliseconds(
					ServiceContainer::getServerConfig().msPerTick
				);

			nextTickTime_ += tickInterval;

			const auto now =
				std::chrono::steady_clock::now();

			if (now - nextTickTime_ > std::chrono::seconds(1)) {
				Logger::logWarn(
					"Server tick loop is more than one second behind.",
					"Server"
				);

				nextTickTime_ =
					now + tickInterval;
			}

			scheduleNextTick();
		}
	);
}

void Server::tick() {
	worldManager_.tick();
	ServiceContainer::getServerConsole().processCommand();
}

bool Server::isRunning() {
	return running_;
}