#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Play::Serverbound {
	class ConfigurationAcknowledgedPacket : public PacketBase<ConfigurationAcknowledgedPacket> {
	public:
		static inline const std::string name = "minecraft:configuration_acknowledged";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::PLAY;
	};
}