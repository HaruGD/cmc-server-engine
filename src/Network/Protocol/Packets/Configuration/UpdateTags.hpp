#pragma once

#include "Network/Protocol/Packet.hpp"
#include "Network/Protocol/Factory/UpdateTagsBuilder.hpp"
#include "Network/Protocol/UpdateTags.hpp"

namespace Configuration::Clientbound {
	class UpdateTagsPacket : public PacketBase<UpdateTagsPacket> {
	public:
		static inline const std::string name = "minecraft:update_tags";
		static constexpr PacketDirection direction = PacketDirection::ClientBound;
		static constexpr SessionState state = SessionState::CONFIGURATION;

		void write(PacketWriter& writer) const {
			writer.writeBytes(UpdateTagsBuilder::build(updateTags));
		}
	};
}