#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Status::Clientbound {
	class PongResponsePacket : public PacketBase<PongResponsePacket> {
	public:
		static inline const std::string name = "minecraft:pong_response";
		static constexpr PacketDirection direction = PacketDirection::ClientBound;
		static constexpr SessionState state = SessionState::STATUS;

		int64_t payload;

		void write(PacketWriter& writer) const {
			writer.writeLong(payload);
		}
	};
}