#pragma once

#include "Network/Protocol/Packet.hpp"
#include <array>

namespace Login::Serverbound {
	class HelloPacket : public PacketBase<HelloPacket> {
	public:
		static inline const std::string name = "minecraft:hello";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::LOGIN;

		std::array<uint8_t, 16> uuid = { 0 };
		std::string username;

		void read(PacketReader& reader) {
			username = reader.readString();

			for (size_t i = 0; i < 16; ++i) {
				uuid[i] = reader.readUnsignedByte();
			}
		}
	};
}