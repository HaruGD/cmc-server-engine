#pragma once

#include "Common.h"

class PacketWriter {
public:
	void writeVarInt(int32_t value);
	void writeString(const std::string& value);
	void writeVarLong(int64_t value);

	void writeBool(bool value);

	void writeByte(int8_t value);
	void writeUnsignedByte(uint8_t value);

	void writeShort(int16_t value);
	void writeInt(int32_t value);
	void writeLong(int64_t value);

	void writeFloat(float value);
	void writeDouble(double value);

	void writeBytes(const std::vector<uint8_t>& bytes);
	void writeUUID(std::string uuidStr);
	void writeUUID(uint64_t mostSigBits, uint64_t leastSigBits);

	void writePosition(int32_t x, int32_t y, int32_t z);

	void clear();
	std::shared_ptr<std::vector<uint8_t>> build(int32_t packetID);

	size_t size() const {
		return dataBuffer_.size();
	}

	const std::vector<uint8_t>& getBuffer() const {
		return dataBuffer_;
	}

private:
	std::vector<uint8_t> dataBuffer_;
};