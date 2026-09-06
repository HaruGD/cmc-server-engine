#pragma once

#include "Network/Protocol/Packet.hpp"
#include "Network/Protocol/Factory/RegistryDataBuilder.hpp"
#include "Network/Protocol/Registries.hpp"

namespace Configuration::Clientbound {
	class RegistryDataPacket : public PacketBase<RegistryDataPacket> {
	public:
		static inline const std::string name = "minecraft:registry_data";
		static constexpr PacketDirection direction = PacketDirection::ClientBound;
		static constexpr SessionState state = SessionState::CONFIGURATION;

		RegistryFolder registry;

		void write(PacketWriter& writer) const {
			writer.writeBytes(
				RegistryDataBuilder::buildFromFolder(
					registry.registryId,
					registry.folder
				)
			);
		}
	};
}