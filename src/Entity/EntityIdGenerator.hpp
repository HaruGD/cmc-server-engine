#pragma once

#include "Common.h"
#include <queue>

class EntityIdGenerator {
private:
	std::queue<int32_t> m_freeIds;

	int32_t m_entityId = 0;

public:
	int32_t getEntityId() {
		if (!m_freeIds.empty()) {
			int32_t id = m_freeIds.front();
			m_freeIds.pop();
			return id;
		}

		return m_entityId++;
	}

	void release(int32_t id) {
		m_freeIds.push(id);
	}
};