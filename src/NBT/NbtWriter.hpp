#pragma once

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

class NbtWriter {
public:
    // NBT 타입 태그 상수
    enum TagType : uint8_t {
        End = 0x00,
        Byte = 0x01,
        Short = 0x02,
        Int = 0x03,
        Long = 0x04,
        Float = 0x05,
        Double = 0x06,
        ByteArray = 0x07,
        String = 0x08,
        List = 0x09,
        Compound = 0x0A,
        IntArray = 0x0B,
        LongArray = 0x0C
    };

    const std::vector<uint8_t>& buffer() const { return buf_; }
    size_t size() const { return buf_.size(); }
    void clear() { buf_.clear(); }

    // ---------- write primitive value (big endian) ----------

    void writeRawByte(uint8_t v) { buf_.push_back(v); }

    void writeRawShort(int16_t v) {
        uint16_t u = static_cast<uint16_t>(v); //same size integer convertion -> bit preservation, safety
        buf_.push_back(static_cast<uint8_t>((u >> 8) & 0xFF));
        buf_.push_back(static_cast<uint8_t>(u & 0xFF));
    }

    void writeRawInt(int32_t v) {
        uint32_t u = static_cast<uint32_t>(v);
        for (int shift = 24; shift >= 0; shift -= 8) {
            buf_.push_back(static_cast<uint8_t>((u >> shift) & 0xFF));
        }
    }

    void writeRawLong(int64_t v) {
        uint64_t u = static_cast<uint64_t>(v);
        for (int shift = 56; shift >= 0; shift -= 8) {
            buf_.push_back(static_cast<uint8_t>((u >> shift) & 0xFF));
        }
    }

    void writeRawFloat(float v) {
        uint32_t bits;
        std::memcpy(&bits, &v, sizeof(bits)); // Bit reinterpretation: memcpy is safe (no strict aliasing violation)
        writeRawInt(static_cast<int32_t>(bits));
    }

    void writeRawDouble(double v) {
        uint64_t bits;
        std::memcpy(&bits, &v, sizeof(bits));
        writeRawLong(static_cast<int64_t>(bits));
    }

    // Name/String: Length (Short, 2 bytes) + UTF-8 bytes
    void writeRawString(const std::string& s) {
        writeRawShort(static_cast<int16_t>(s.size()));
        buf_.insert(buf_.end(), s.begin(), s.end());
    }

    // ---------- Named Tag Helper ----------
    // Write tag header only: [Type][Name Length][Name]. Value is appended by the caller.
    void writeTagHeader(TagType type, const std::string& name) {
        writeRawByte(static_cast<uint8_t>(type));
        writeRawString(name);
    }

    void writeByteTag(const std::string& name, int8_t v) {
        writeTagHeader(Byte, name);
        writeRawByte(static_cast<uint8_t>(v));
    }

    void writeShortTag(const std::string& name, int16_t v) {
        writeTagHeader(Short, name);
        writeRawShort(v);
    }

    void writeIntTag(const std::string& name, int32_t v) {
        writeTagHeader(Int, name);
        writeRawInt(v);
    }

    void writeLongTag(const std::string& name, int64_t v) {
        writeTagHeader(Long, name);
        writeRawLong(v);
    }

    void writeFloatTag(const std::string& name, float v) {
        writeTagHeader(Float, name);
        writeRawFloat(v);
    }

    void writeDoubleTag(const std::string& name, double v) {
        writeTagHeader(Double, name);
        writeRawDouble(v);
    }

    void writeStringTag(const std::string& name, const std::string& v) {
        writeTagHeader(String, name);
        writeRawString(v);
    }

    void writeByteArrayTag(const std::string& name, const std::vector<int8_t>& arr) {
        writeTagHeader(ByteArray, name);
        writeRawInt(static_cast<int32_t>(arr.size()));
        for (int8_t b : arr) writeRawByte(static_cast<uint8_t>(b));
    }

    void writeIntArrayTag(const std::string& name, const std::vector<int32_t>& arr) {
        writeTagHeader(IntArray, name);
        writeRawInt(static_cast<int32_t>(arr.size()));
        for (int32_t i : arr) writeRawInt(i);
    }

    void writeLongArrayTag(const std::string& name, const std::vector<int64_t>& arr) {
        writeTagHeader(LongArray, name);
        writeRawInt(static_cast<int32_t>(arr.size()));
        for (int64_t l : arr) writeRawLong(l);
    }

    // --------- Compound ----------
    // Usage:
    //  writer.beginCompound("root");
    //    writer.writeIntTag("foo", 1);
    //    writer.beginCompound("nested");
    //      ...
    //    writer.endCompound();
    //  writer.endCompound();
    void beginCompound(const std::string& name) {
        writeTagHeader(Compound, name);
    }

    // For Network NBT only: The 1.20.2+ protocol completely omits the name field
    // (the 2-byte length + name after the type byte) in the root Compound tag.
    // Always use this function when starting the top-level Compound for Registry Data
    // or other packets. Do NOT use beginCompound(empty_string) - it appends redundant
    // 00 00 bytes and breaks client decoding.
    void beginRootCompound() {
        writeRawByte(static_cast<uint8_t>(Compound)); // Type byte only (no name)
    }

    void endCompound() {
        writeRawByte(End);
    }

    // ---------- List ----------
    // List elements are anonymous (no name field). Use the write*Value methods (below) to write elements.
    // Usage:
    //   writer.beginList("items", NbtWriter::Compound, count);
    //   for (...) { 
    //       writer.beginCompoundValue(); 
    //       ...; 
    //       writer.endCompound(); 
    //   }
    void beginList(const std::string& name, TagType elementType, int32_t count) {
        writeTagHeader(List, name);
        writeRawByte(static_cast<uint8_t>(elementType));
        writeRawInt(count);
    }

    // For list elements only (values only, no name) — Compound elements write fields directly without a header, then call endCompound()
    void beginCompoundValue() { /* Compound elements have no header: no extra handling needed */ }

    void writeByteValue(int8_t v) { writeRawByte(static_cast<uint8_t>(v)); }
    void writeShortValue(int16_t v) { writeRawShort(v); }
    void writeIntValue(int32_t v) { writeRawInt(v); }
    void writeLongValue(int64_t v) { writeRawLong(v); }
    void writeFloatValue(float v) { writeRawFloat(v); }
    void writeDoubleValue(double v) { writeRawDouble(v); }
    void writeStringValue(const std::string& v) { writeRawString(v); }

private:
    std::vector<uint8_t> buf_;
};

/*
=== Usage Example: Encoding a Single Biome Registry Entry ===

NbtWriter w;
w.beginCompound("");                       // Top-level root compound (name is usually an empty string)
    w.writeFloatTag("temperature", 0.8f);
    w.writeFloatTag("downfall", 0.4f);
    w.writeByteTag("has_precipitation", 0);
    w.beginCompound("effects");
        w.writeIntTag("sky_color", 7907327);
        w.writeIntTag("fog_color", 12638463);
        w.writeIntTag("water_color", 4159204);
        w.writeIntTag("water_fog_color", 329011);
    w.endCompound();
w.endCompound();

const std::vector<uint8_t>& bytes = w.buffer();
// Insert these bytes directly into the Data field of the Registry Data packet.

=== List Example: String List ===

NbtWriter w;
w.beginCompound("");
    w.beginList("values", NbtWriter::String, 2);
        w.writeStringValue("minecraft:plains");
        w.writeStringValue("minecraft:forest");
w.endCompound();

Note: When placing Compounds inside a List, each Compound element is an
anonymous value. Write the fields directly without an extra header,
and close each with endCompound() (0x00) at the end.
*/