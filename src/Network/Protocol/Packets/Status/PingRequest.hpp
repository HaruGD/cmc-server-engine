#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Status::Serverbound {
	class PingRequestPacket : public PacketBase<PingRequestPacket> {
	public:
		static inline const std::string name = "minecraft:ping_request";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::STATUS;

		int64_t payload;

		void read(PacketReader& reader) {
			payload = reader.readLong();
		}
	};

}