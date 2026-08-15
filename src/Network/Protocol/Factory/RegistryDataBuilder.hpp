#pragma once

#include "Common.h"
#include "NBT/NbtWriter.hpp"
#include "Network/Packet/PacketWriter.hpp"
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

namespace fs = std::filesystem;
using json = nlohmann::json;

// data/<folderPath>/*.json 을 읽어서
// 실제 Registry Data 패킷(등록 이름 = Registry ID, 파일 하나당 엔트리 하나) 바이트를 만든다.
// name/id/element 래퍼 구조가 아니라, 프로토콜이 요구하는
// [Registry ID][Entries: (Entry ID, Has Data, NBT)] 형태 그대로 만든다.
class RegistryDataBuilder {
public:
    // registryId 예: "minecraft:worldgen/biome"
    // folderPath 예: "worldgen/biome" (data/worldgen/biome/*.json 을 읽음)
    static std::shared_ptr<std::vector<uint8_t>> buildFromFolder(
        int32_t packetId,
        const std::string& registryId,
        const std::string& folderPath)
    {
        std::string fullPath = "data/" + folderPath;
        if (!fs::exists(fullPath) || !fs::is_directory(fullPath)) {
            std::cerr << "[RegistryData] Folder not found: " << fullPath << std::endl;
            return nullptr;
        }

        // 1. 폴더 안 파일들을 먼저 순서대로 모은다 (순서 = 숫자 ID 순서이므로 정렬해서 일관성 유지)
        std::vector<fs::path> files;
        for (const auto& entry : fs::directory_iterator(fullPath)) {
            if (fs::is_regular_file(entry.path()) && entry.path().extension() == ".json") {
                files.push_back(entry.path());
            }
        }
        std::sort(files.begin(), files.end());

        // 2. 패킷 조립
        PacketWriter w;
        w.writeString(registryId);              // Registry ID (Identifier)
        w.writeVarInt((int32_t)files.size());    // Entries 배열 길이

        for (auto& path : files) {
            std::string entryName = "minecraft:" + path.stem().string();

            //std::cout << "[RegistryData] Encoding: " << path << std::endl;  // 디버그용 — 어떤 파일에서 죽는지 확인

            w.writeString(entryName);  // Entry ID
            w.writeBool(true);          // Has Data = true (항상 NBT 채워서 보냄)

            // element 부분만 NBT로 인코딩 — 루트 컴파운드는 이름 없음
            std::vector<uint8_t> nbtBytes = encodeEntryNbt(path);

            //std::cout
            //    << "[RegistryData] Entry ID: "
            //    << entryName
            //    << ", NBT Size: "
            //    << nbtBytes.size()
            //    << "\n[NBT HEX] ";

            //const std::size_t dumpSize =
            //    std::min<std::size_t>(nbtBytes.size(), 64);

            //for (std::size_t i = 0; i < dumpSize; ++i) {
            //    std::printf("%02X ", nbtBytes[i]);
            //}

            //std::printf("\n");

            w.writeBytes(nbtBytes);
        }

        auto packet = w.build(packetId);

        //if (packet) {
        //    std::cout
        //        << "[RegistryData] Final Packet Size: "
        //        << packet->size()
        //        << "\n[PACKET HEX] ";

        //    const std::size_t dumpSize =
        //        std::min<std::size_t>(
        //            packet->size(),
        //            128
        //        );

        //    for (std::size_t i = 0; i < dumpSize; ++i) {
        //        std::printf("%02X ", (*packet)[i]);
        //    }

        //    std::printf("\n");
        //}
        return packet;
    }

private:
    static std::vector<uint8_t> encodeEntryNbt(const fs::path& jsonPath) {
        NbtWriter nw;
        nw.beginRootCompound();  // ← 이름 없는 루트, name/id 래퍼 없음

        try {
            std::ifstream file(jsonPath);
            if (file.is_open()) {
                json j;
                file >> j;
                if (j.is_object()) {
                    for (auto& [key, value] : j.items()) {
                        convertJsonToTag(nw, key, value);
                    }
                }
            }
        }
        catch (const std::exception& e) {
            std::cerr << "[RegistryData] Failed to parse " << jsonPath << ": " << e.what() << std::endl;
        }

        nw.endCompound();
        return nw.buffer();
    }

    static NbtWriter::TagType deduceNbtType(const json& val) {
        if (val.is_string())         return NbtWriter::String;
        if (val.is_boolean())        return NbtWriter::Byte;
        if (val.is_number_integer()) return NbtWriter::Int;
        if (val.is_number_float())   return NbtWriter::Float;
        if (val.is_object())         return NbtWriter::Compound;
        if (val.is_array())          return NbtWriter::List;
        return NbtWriter::End;
    }

    static void convertJsonToTag(NbtWriter& w, const std::string& key, const json& val) {
        if (val.is_string()) {
            w.writeStringTag(key, val.get<std::string>());
        }
        else if (val.is_number_integer()) {
            w.writeIntTag(key, val.get<int32_t>());
        }
        else if (val.is_number_float()) {
            w.writeFloatTag(key, val.get<float>()); // 바이옴 등 대부분 필드는 Float 기대함
        }
        else if (val.is_boolean()) {
            w.writeByteTag(key, val.get<bool>() ? 1 : 0);
        }
        else if (val.is_object()) {
            w.beginCompound(key);
            for (auto& [subKey, subVal] : val.items()) {
                convertJsonToTag(w, subKey, subVal);
            }
            w.endCompound();
        }
        else if (val.is_array()) {
            NbtWriter::TagType elemType = NbtWriter::End;
            if (!val.empty()) elemType = deduceNbtType(val.front());

            w.beginList(key, elemType, static_cast<int32_t>(val.size()));
            for (const auto& subVal : val) {
                convertJsonToValue(w, subVal);
            }
        }
    }

    static void convertJsonToValue(NbtWriter& w, const json& val) {
        if (val.is_string())              w.writeStringValue(val.get<std::string>());
        else if (val.is_number_integer()) w.writeIntValue(val.get<int32_t>());
        else if (val.is_number_float())   w.writeFloatValue(val.get<float>());
        else if (val.is_boolean())        w.writeByteValue(val.get<bool>() ? 1 : 0);
        else if (val.is_object()) {
            for (auto& [subKey, subVal] : val.items()) {
                convertJsonToTag(w, subKey, subVal);
            }
            w.endCompound(); // 리스트 안 컴파운드 요소는 이름 없이 필드만 쓰고 End로 닫음
        }
        else if (val.is_array()) {
            NbtWriter::TagType elemType = NbtWriter::End;
            if (!val.empty()) elemType = deduceNbtType(val.front());
            w.writeRawByte(static_cast<uint8_t>(elemType));
            w.writeRawInt(static_cast<int32_t>(val.size()));
            for (const auto& subVal : val) {
                convertJsonToValue(w, subVal);
            }
        }
    }
};