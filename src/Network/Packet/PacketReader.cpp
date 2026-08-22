#include "Network/Packet/PacketReader.hpp"


PacketReader::PacketReader(const std::vector<uint8_t>& buffer)
    : buffer_(buffer), offset_(0) {
}

int32_t PacketReader::readVarInt() {
    uint32_t value = 0;
    size_t shift = 0;

    while (true) {
        if (offset_ >= buffer_.size()) {
            throw std::runtime_error("PacketReader: Buffer underflow while reading VarInt");
        }

        uint8_t byte = buffer_[offset_++];
        value |= static_cast<uint32_t>(byte & 0x7F) << shift;

        if ((byte & 0x80) == 0) {
            break;
        }

        shift += 7;
        if (shift >= 35) {
            throw std::runtime_error("PacketReader: VarInt is too big");
        }
    }

    return static_cast<int32_t>(value);
}

uint8_t PacketReader::readUnsignedByte() {
    if (offset_ >= buffer_.size()) {
        throw std::runtime_error("PacketReader: Buffer underflow while reading Byte");
    }
    return buffer_[offset_++];
}

uint16_t PacketReader::readUnsignedShort() {
    if (offset_ + 2 > buffer_.size()) {
        throw std::runtime_error("PacketReader: Buffer underflow while reading Short");
    }

    uint16_t value = (static_cast<uint16_t>(buffer_[offset_]) << 8) |
        (static_cast<uint16_t>(buffer_[offset_ + 1]));
    offset_ += 2;
    return value;
}

std::string PacketReader::readString() {
    int32_t length = readVarInt();

    if (length < 0) {
        throw std::runtime_error("PacketReader: Negative string length");
    }

    if (offset_ + static_cast<size_t>(length) > buffer_.size()) {
        throw std::runtime_error("PacketReader: Buffer underflow while reading String");
    }

    std::string str(buffer_.begin() + offset_, buffer_.begin() + offset_ + length);
    offset_ += length;
    return str;
}

bool PacketReader::hasRemaining() const {
    return offset_ < buffer_.size();
}

int16_t PacketReader::readShort() {
    uint16_t value = readUnsignedShort();
    return static_cast<int16_t>(value);
}

int32_t PacketReader::readInt() {
    if (offset_ + 4 > buffer_.size()) {
        throw std::runtime_error("PacketReader: Buffer underflow while reading Int");
    }

    uint32_t value = (static_cast<uint32_t>(buffer_[offset_]) << 24) |
                     (static_cast<uint32_t>(buffer_[offset_ + 1]) << 16) |
                     (static_cast<uint32_t>(buffer_[offset_ + 2]) << 8) |
                     (static_cast<uint32_t>(buffer_[offset_ + 3]));
    offset_ += 4;
    return static_cast<int32_t>(value);
}

int64_t PacketReader::readLong() {
    if (offset_ + 8 > buffer_.size()) {
        throw std::runtime_error("PacketReader: Buffer underflow while reading Long");
    }

    uint64_t value = 0;
    for (int i = 0; i < 8; ++i) {
        value = (value << 8) | static_cast<uint64_t>(buffer_[offset_ + i]);
    }
    offset_ += 8;

    return static_cast<int64_t>(value);
}

uint32_t PacketReader::readUnsignedInt() {
    if (offset_ + 4 > buffer_.size()) {
        throw std::runtime_error("PacketReader: Buffer underflow while reading UnsignedInt");
    }

    uint32_t value = (static_cast<uint32_t>(buffer_[offset_]) << 24) |
                     (static_cast<uint32_t>(buffer_[offset_ + 1]) << 16) |
                     (static_cast<uint32_t>(buffer_[offset_ + 2]) << 8) |
                     (static_cast<uint32_t>(buffer_[offset_ + 3]));
    offset_ += 4;
    return value;
}

bool PacketReader::readBoolean() {
    return readUnsignedByte() != 0;
}

double PacketReader::readDouble() {
    const uint64_t bits = static_cast<uint64_t>(readLong());
    return std::bit_cast<double>(bits);
}

float PacketReader::readFloat() {
    const uint32_t bits = static_cast<uint32_t>(readInt());
    return std::bit_cast<float>(bits);
}

BlockPos PacketReader::readPosition() {
    uint64_t value = readLong();

    int32_t x = static_cast<int32_t>(value >> 38);
    int32_t y = static_cast<int32_t>(value & 0xFFF);
    int32_t z = static_cast<int32_t>((value >> 12) & 0x3FFFFFF);

    if (x >= 0x2000000) {
        x -= 0x4000000;
    }

    if (y >= 0x800) {
        y -= 0x1000;
    }

    if (z >= 0x2000000) {
        z -= 0x4000000;
    }

    return { x, y, z };
}