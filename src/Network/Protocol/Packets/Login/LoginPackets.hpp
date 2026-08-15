#pragma once

#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include <array>

struct LoginStartPacket {
	std::string username;
	std::array<uint8_t, 16> playerUuid = { 0 };

	void read(PacketReader& reader) {
		username = reader.readString();

		for (size_t i = 0; i < 16; ++i) {
			playerUuid[i] = reader.readUnsignedByte();
		}
	}
};

struct LoginSuccessPacket {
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