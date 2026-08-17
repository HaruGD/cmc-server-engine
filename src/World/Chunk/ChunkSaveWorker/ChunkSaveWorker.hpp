#pragma once

#include "Common.h"
#include "World/Chunk/ChunkSnapshotGenerator/ChunkSnapshotGenerator.hpp"
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>

struct ChunkSaveRequest {
	int32_t x = 0;
	int32_t z = 0;

	uint64_t revision = 0;

	ChunkSnapshot snapshot;
};

struct ChunkSaveResult {
	int32_t x = 0;
	int32_t z = 0;

	uint64_t revision = 0;

	bool success = false;
};

class ChunkSaveWorker {
public:
	~ChunkSaveWorker();

	void start();
	void shutdown();

	void requestSave(ChunkSaveRequest request);
	bool tryGetResult(ChunkSaveResult& result);

private:
	void workerLoop();

	ChunkSaveResult saveChunk(ChunkSaveRequest request);

private:
	std::thread m_thread;
	bool m_running = false;

	std::mutex m_requestMutex;
	std::condition_variable m_requestCondition;
	std::queue<ChunkSaveRequest> m_requests;

	std::mutex m_resultMutex;
	std::queue<ChunkSaveResult> m_results;
};