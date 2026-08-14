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

    // ---------- 원시 값 쓰기 (빅엔디안) ----------

    void writeRawByte(uint8_t v) { buf_.push_back(v); }

    void writeRawShort(int16_t v) {
        uint16_t u = static_cast<uint16_t>(v); // 같은 크기 정수 변환 -> 비트 보존, 안전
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
        std::memcpy(&bits, &v, sizeof(bits)); // 비트 재해석: memcpy가 안전 (strict aliasing 위반 없음)
        writeRawInt(static_cast<int32_t>(bits));
    }

    void writeRawDouble(double v) {
        uint64_t bits;
        std::memcpy(&bits, &v, sizeof(bits));
        writeRawLong(static_cast<int64_t>(bits));
    }

    // 이름/문자열: 길이(Short, 2바이트) + UTF-8 바이트
    void writeRawString(const std::string& s) {
        writeRawShort(static_cast<int16_t>(s.size()));
        buf_.insert(buf_.end(), s.begin(), s.end());
    }

    // ---------- Named Tag 헬퍼 ----------
    // 태그 헤더만 쓴다: [타입][이름길이][이름]. 값은 호출부에서 이어서 씀.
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

    // ---------- Compound ----------
    // 사용법:
    //   writer.beginCompound("root");
    //     writer.writeIntTag("foo", 1);
    //     writer.beginCompound("nested");
    //       ...
    //     writer.endCompound();
    //   writer.endCompound();
    void beginCompound(const std::string& name) {
        writeTagHeader(Compound, name);
    }

    // 네트워크 NBT 전용: 1.20.2+ 프로토콜은 "루트" Compound 태그에
    // 이름 필드(타입 바이트 뒤의 2바이트 길이 + 이름) 자체가 없음.
    // Registry Data / 기타 패킷에서 최상위 Compound를 시작할 땐
    // 반드시 이걸 쓸 것 (beginCompound("") 쓰면 안 됨 — 여분의
    // 00 00 이 붙어서 클라이언트 디코딩이 깨짐).
    void beginRootCompound() {
        writeRawByte(static_cast<uint8_t>(Compound)); // 이름 없이 타입 바이트만
    }

    void endCompound() {
        writeRawByte(End);
    }

    // ---------- List ----------
    // 리스트 요소는 이름이 없으므로, 요소 쓰기는 write*Value 계열(아래)을 사용
    // 사용법:
    //   writer.beginList("items", NbtWriter::Compound, count);
    //   for (...) { writer.beginCompoundValue(); ...; writer.endCompound(); }
    void beginList(const std::string& name, TagType elementType, int32_t count) {
        writeTagHeader(List, name);
        writeRawByte(static_cast<uint8_t>(elementType));
        writeRawInt(count);
    }

    // 리스트 안의 값 전용(이름 없이 값만) — Compound 요소는 헤더 없이 바로 필드들 쓰고 endCompound()
    void beginCompoundValue() { /* Compound 요소는 헤더가 없음: 별도 처리 불필요 */ }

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
=== 사용 예시: 바이옴 레지스트리 엔트리 하나 인코딩 ===

NbtWriter w;
w.beginCompound("");                       // 최상위 루트 컴파운드 (이름은 보통 빈 문자열)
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
// 이 bytes를 Registry Data 패킷의 "Data" 필드에 그대로 삽입

=== List 예시: 문자열 리스트 ===

NbtWriter w;
w.beginCompound("");
    w.beginList("values", NbtWriter::String, 2);
        w.writeStringValue("minecraft:plains");
        w.writeStringValue("minecraft:forest");
w.endCompound();

주의: List 안에 Compound가 들어가는 경우, 각 Compound 요소는
"이름 없는 값"이라 별도 헤더 없이 바로 필드들을 쓰고 마지막에 endCompound()(0x00)로 닫으면 됩니다.
*/