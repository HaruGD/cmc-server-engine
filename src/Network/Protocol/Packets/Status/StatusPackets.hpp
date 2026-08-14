#pragma once

#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"

struct StatusRequestPacket {
	void read(PacketReader& reader) {}
};

struct StatusResponsePacket {
	std::string jsonResponse;

	void write(PacketWriter& writer) const {
		writer.writeString(jsonResponse);
	}
};

struct PingPongPacket32 {
	int32_t id;

	void read(PacketReader& reader) {
		id = reader.readInt();
	}

	void write(PacketWriter& writer) const {
		writer.writeInt(id);
	}
};

struct PingPongPacket64 {
	int64_t payload;

	void read(PacketReader& reader) {
		payload = reader.readLong();
	}

	void write(PacketWriter& writer) const {
		writer.writeLong(payload);
	}
};