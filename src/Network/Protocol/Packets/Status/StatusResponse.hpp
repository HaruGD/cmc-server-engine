#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Status::Clientbound {
	class StatusResponsePacket : public PacketBase<StatusResponsePacket> {
	public:
		static inline const std::string name = "minecraft:status_response";
		static constexpr PacketDirection direction = PacketDirection::ClientBound;
		static constexpr SessionState state = SessionState::STATUS;

		std::string response;

		void write(PacketWriter& writer) const {
			writer.writeString(response);
		}
	};
}