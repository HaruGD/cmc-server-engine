#pragma once

#include "Common.h"
#include "Network/Session/Session.hpp"

namespace ContainerClick {
	int32_t memuSlotToInventorySlot(int32_t slot);

	void handlePickup(std::shared_ptr<Session> session, int16_t slot, int8_t button);
	void handleQuickMove(std::shared_ptr<Session> session, int16_t slot, int8_t button);
	void handleSwap(std::shared_ptr<Session> session, int16_t slot, int8_t button);
	void handleClone(std::shared_ptr<Session> session, int16_t slot, int8_t button);
	void handleThrow(std::shared_ptr<Session> session, int16_t slot, int8_t button);
	void handleQuickCraft(std::shared_ptr<Session> session, int16_t slot, int8_t button);
	void handlePickupAll(std::shared_ptr<Session> session, int16_t slot, int8_t button);
}