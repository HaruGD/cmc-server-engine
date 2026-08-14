#pragma once

#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"

struct FinishConfigPacket {
	void write(PacketWriter& writer) const {

	}
};

struct AcknowledgeFinishConfigPacket {
	void read(PacketReader& reader) {

	}
};