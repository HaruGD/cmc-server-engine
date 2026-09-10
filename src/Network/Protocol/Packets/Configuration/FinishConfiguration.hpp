#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Configuration::Clientbound {
	class FinishConfigurationPacket : public PacketBase<FinishConfigurationPacket> {
	public:
		static inline const std::string name = "minecraft:finish_configuration";
		static constexpr PacketDirection direction = PacketDirection::ClientBound;
		static constexpr SessionState state = SessionState::CONFIGURATION;
	};
}

namespace Configuration::Serverbound {
	class FinishConfigurationPacket : public PacketBase<FinishConfigurationPacket> {
	public:
		static inline const std::string name = "minecraft:finish_configuration";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::CONFIGURATION;
	};
}