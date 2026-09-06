#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Status::Serverbound {
	class StatusRequestPacket : public PacketBase<StatusRequestPacket> {
	public:
		static inline const std::string name = "minecraft:status_request";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::STATUS;
	};
}