#pragma once

#include "Common.h"
#include "Logger/Logger.hpp"

class Session;
class PacketReader;

class PlayHandler {
public:
	static void handlePosition(std::shared_ptr<Session> session, PacketReader& reader);
	static void handlePositionRotation(std::shared_ptr<Session> session, PacketReader& reader);
	static void handleRotation(std::shared_ptr<Session> session, PacketReader& reader);

	static void handlePlayerAbilities(std::shared_ptr<Session> session, PacketReader& reader);
	
	static void handlePlayerAction(std::shared_ptr<Session> session, PacketReader& reader);

	static void handleContainerClick(std::shared_ptr<Session> session, PacketReader& reader);
};