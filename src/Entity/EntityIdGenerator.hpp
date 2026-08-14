#pragma once

#include "Common.h"

class EntityIdGenerator {
private:
	int32_t m_entityId = 0;

	void addEntityId() {
		m_entityId += 1;
	}

public:
	int32_t getEntityId() {
		addEntityId();
		return m_entityId - 1;
	}
};