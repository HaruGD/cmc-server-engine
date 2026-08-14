#include "Network/Packet/PacketWriter.hpp"

void PacketWriter::writeVarInt(int value) {
	uint32_t uValue = static_cast<uint32_t>(value);

	while (true) {
		uint8_t currentByte = static_cast<uint8_t>(uValue & 0x7F);
		uValue >>= 7;

		if (uValue != 0) {
			currentByte |= 0x80;
			dataBuffer_.push_back(currentByte);
		}
		else {
			dataBuffer_.push_back(currentByte);
			break;
		}
	}
}

void PacketWriter::writeString(const std::string& text) {
	int32_t stringLength = static_cast<int32_t>(text.length());
	writeVarInt(stringLength);

	dataBuffer_.insert(dataBuffer_.end(), text.begin(), text.end());
}

void PacketWriter::writeVarLong(int64_t value) {
	uint64_t uValue = static_cast<uint64_t>(value);

	while (true) {
		uint8_t currentByte = static_cast<uint8_t>(uValue & 0x7F);
		uValue >>= 7;

		if (uValue != 0) {
			currentByte |= 0x80;
			dataBuffer_.push_back(currentByte);
		}
		else {
			dataBuffer_.push_back(currentByte);
			break;
		}
	}
}

void PacketWriter::writeBool(bool value) {
	dataBuffer_.push_back(value ? 0x01 : 0x00);
}

void PacketWriter::writeByte(int8_t value) {
	dataBuffer_.push_back(static_cast<uint8_t>(value));
}

void PacketWriter::writeUnsignedByte(uint8_t value) {
	dataBuffer_.push_back(value);
}

void PacketWriter::writeShort(int16_t value) {
	uint16_t uValue = static_cast<uint16_t>(value);
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 8) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>(uValue & 0xFF));
}

void PacketWriter::writeInt(int32_t value) {
	uint32_t uValue = static_cast<uint32_t>(value);
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 24) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 16) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 8) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>(uValue & 0xFF));
}

void PacketWriter::writeLong(int64_t value) {
	uint64_t uValue = static_cast<uint64_t>(value);
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 56) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 48) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 40) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 32) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 24) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 16) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>((uValue >> 8) & 0xFF));
	dataBuffer_.push_back(static_cast<uint8_t>(uValue & 0xFF));
}

void PacketWriter::writeFloat(float value) {
	uint32_t intValue = std::bit_cast<uint32_t>(value);

	writeInt(static_cast<int32_t>(intValue));
}

void PacketWriter::writeDouble(double value) {
	uint64_t intValue = std::bit_cast<uint64_t>(value);

	writeLong(static_cast<int64_t>(intValue));
}

void PacketWriter::writeBytes(const std::vector<uint8_t>& bytes) {
	dataBuffer_.insert(dataBuffer_.end(), bytes.begin(), bytes.end());
}

void PacketWriter::writeUUID(std::string uuidStr) {
	uuidStr.erase(std::remove(uuidStr.begin(), uuidStr.end(), '-'), uuidStr.end());

	std::string mostStr = uuidStr.substr(0, 16);
	std::string leastStr = uuidStr.substr(16, 16);

	uint64_t most = std::stoull(mostStr, nullptr, 16);
	uint64_t least = std::stoull(leastStr, nullptr, 16);

	writeLong(static_cast<int64_t>(most));
	writeLong(static_cast<int64_t>(least));
}

void PacketWriter::writeUUID(uint64_t mostSigBits, uint64_t leastSigBits) {
	writeLong(static_cast<int64_t>(mostSigBits));
	writeLong(static_cast<int64_t>(leastSigBits));
}

void PacketWriter::clear() {
	dataBuffer_.clear();
}

std::shared_ptr<std::vector<uint8_t>> PacketWriter::build(int32_t packetID) {
	PacketWriter tempIdWriter;
	tempIdWriter.writeVarInt(packetID);

	int32_t totalLength = static_cast<int32_t>(tempIdWriter.dataBuffer_.size() + dataBuffer_.size());

	auto finalPacket = std::make_shared<std::vector<uint8_t>>();

	PacketWriter lengthWriter;
	lengthWriter.writeVarInt(totalLength);

	finalPacket->insert(finalPacket->end(), lengthWriter.dataBuffer_.begin(), lengthWriter.dataBuffer_.end());
	finalPacket->insert(finalPacket->end(), tempIdWriter.dataBuffer_.begin(), tempIdWriter.dataBuffer_.end());
	finalPacket->insert(finalPacket->end(), dataBuffer_.begin(), dataBuffer_.end());

	clear();

	return finalPacket;
}

void PacketWriter::writePosition(
	int32_t x,
	int32_t y,
	int32_t z)
{
	const uint64_t packed =
		((static_cast<uint64_t>(x) & 0x3FFFFFFULL) << 38) |
		((static_cast<uint64_t>(z) & 0x3FFFFFFULL) << 12) |
		(static_cast<uint64_t>(y) & 0xFFFULL);

	writeLong(static_cast<int64_t>(packed));
}