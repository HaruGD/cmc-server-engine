#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Handshake::Serverbound {
	class HandshakePacket : public PacketBase<HandshakePacket> {
	public:
		static inline const std::string name = "minecraft:intention";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::HANDSHAKE;

		int32_t protocolVersion = 0;
		std::string serverAddress;
		uint16_t serverPort = 0;
		int32_t nextState = 0;

		void read(PacketReader& reader) {
			protocolVersion = reader.readVarInt();
			serverAddress = reader.readString();
			serverPort = reader.readUnsignedShort();
			nextState = reader.readVarInt();
		}
	};
}