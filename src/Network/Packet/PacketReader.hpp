#pragma once

#include "Common.h"

class PacketReader {
public:
	explicit PacketReader(const std::vector<uint8_t>& buffer);
	~PacketReader() = default;

	int32_t readVarInt();

	uint8_t readUnsignedByte();
	uint16_t readUnsignedShort();

	int16_t readShort();
	int32_t readInt();
	int64_t readLong();

	uint32_t readUnsignedInt();

	std::string readString();

	double readDouble();
	float readFloat();

	bool readBoolean();

	BlockPos readPosition();

	bool hasRemaining() const;

private:
	const std::vector<uint8_t>& buffer_;
	size_t offset_ = 0;
};