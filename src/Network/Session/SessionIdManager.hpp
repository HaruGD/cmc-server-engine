#pragma once

#include "Common.h"

class SessionIdManager {
public:
	uint64_t getId() {
		return m_nextId++;
	}

private:
	uint64_t m_nextId = 0;
};