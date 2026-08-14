#pragma once

#include "Common.h"

class PacketReader;
class Session;

class Handler {
public:
	static void handleHandshake(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId);
	static void handleStatus(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId);
	static void handleLogin(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId);
	static void handleConfig(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId);
	static void handlePlay(std::shared_ptr<Session> session, PacketReader& reader, uint32_t packetId);
};