#include "PacketProtocol.hpp"
#include "Service/ServiceContainer.hpp"

int32_t getPacketProtocolId(const std::string& name, PacketDirection direction, SessionState state) {
	return ServiceContainer::getPacketRegistry().getPacketId(
		name,
		direction,
		state
	);
}