#pragma once

#include "Network/Protocol/Packet.hpp"

namespace Configuration::Clientbound {
	class UpdateEnabledFeaturesPacket : public PacketBase<UpdateEnabledFeaturesPacket> {
	public:
		static inline const std::string name = "minecraft:update_enabled_features";
		static constexpr PacketDirection direction = PacketDirection::ClientBound;
		static constexpr SessionState state = SessionState::CONFIGURATION;

		std::vector<std::string> features;

		void write(PacketWriter& writer) const {
			writer.writeVarInt(static_cast<int32_t>(features.size()));

			for (const auto& feature : features) {
				writer.writeString(feature);
			}
		}
	};
}