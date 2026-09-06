#pragma once

#include "Network/Protocol/Packet.hpp"
#include <array>

namespace Login::Clientbound {
	class LoginFinishedPacket : public PacketBase<LoginFinishedPacket> {
	public:
		static inline const std::string name = "minecraft:login_finished";
		static constexpr PacketDirection direction = PacketDirection::ClientBound;
		static constexpr SessionState state = SessionState::LOGIN;

		std::array<uint8_t, 16> uuid = { 0 };
		std::string username;

		void write(PacketWriter& writer) const {
			for (size_t i = 0; i < 16; ++i) {
				writer.writeUnsignedByte(uuid[i]);
			}

			writer.writeString(username);

			writer.writeVarInt(0);
		}
	};
}