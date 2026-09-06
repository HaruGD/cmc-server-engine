#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Configuration::Serverbound {
	class ClientInformationPacket : public PacketBase<ClientInformationPacket> {
	public:
		static inline const std::string name = "minecraft:client_information";
		static constexpr PacketDirection direction = PacketDirection::ServerBound;
		static constexpr SessionState state = SessionState::CONFIGURATION;

		std::string locale;
		int8_t viewDistance;

		int32_t chatMode;
		bool chatColors;

		uint8_t skinParts;
		int32_t mainHand;

		bool enableTextFiltering;
		bool allowServerListings;

		int32_t particleStatus;

		void read(PacketReader& reader) {
			locale = reader.readString();
			viewDistance = static_cast<int8_t>(reader.readUnsignedByte());

			chatMode = reader.readVarInt();
			chatColors = reader.readBoolean();

			skinParts = reader.readUnsignedByte();
			mainHand = reader.readVarInt();

			enableTextFiltering = reader.readBoolean();
			allowServerListings = reader.readBoolean();

			particleStatus = reader.readVarInt();
		}
	};
}