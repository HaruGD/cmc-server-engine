#pragma once

#include "Common.h"
#include "Network/Packet/PacketReader.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include "PacketProtocol.hpp"
#include "Logger/Logger.hpp"

class Packet {
public:
	virtual ~Packet() = default;

	void read(PacketReader& reader) {}
	void write(PacketWriter& writer) const {}
};

template<typename T>
class PacketBase : public Packet {
public:
	static int32_t getProtocolId() {
		static const int32_t id = getPacketProtocolId(
			T::name,
			T::direction,
			T::state
		);

		if (id < 0) {
			Logger::logError("Invalid Packet ID: " + T::name, "Packet");
		}

		return id;
	}

	auto build() const {
		PacketWriter writer;

		static_cast<const T*>(this)->write(writer);

		return writer.build(getProtocolId());
	}
};