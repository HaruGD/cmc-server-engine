#pragma once

#include "Common.h"
#include "Network/Protocol/Packet.hpp"
#include "Network/Handlers/Handlers.hpp"
#include "Network/Packet/PacketReader.hpp"

class Session;

class PacketDispatcher {
public:
	void dispatch(std::shared_ptr<Session> session, const std::vector<uint8_t>& rawData) const;
};