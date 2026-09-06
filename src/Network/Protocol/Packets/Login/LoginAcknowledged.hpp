#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Login::Serverbound {
	class LoginAcknowledgedPacket : public PacketBase<LoginAcknowledgedPacket> {
	public:
		static inline const std::string name = "minecraft:login_acknowledged";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::LOGIN;
	};
}