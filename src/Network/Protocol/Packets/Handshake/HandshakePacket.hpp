#pragma once

#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"

struct HandshakePacket {
	int32_t protocolVersion;
	std::string serverAddress;
	uint16_t serverPort;
	int32_t nextState;

	void read(PacketReader& reader) {
		protocolVersion = reader.readVarInt();
		serverAddress = reader.readString();
		serverPort = reader.readUnsignedShort();
		nextState = reader.readVarInt();
	}
};

#endif