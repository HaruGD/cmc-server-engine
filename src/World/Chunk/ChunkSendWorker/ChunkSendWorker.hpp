#pragma once

#include "World/Chunk/ChunkSnapshotGenerator/ChunkSnapshotGenerator.hpp"
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>

class Session;

struct ChunkSendRequest {
	int32_t playerId = 0;

	int32_t x;
	int32_t z;

	std::weak_ptr<Session> session;

	ChunkSnapshot snapshot;
};

struct ChunkSendResult {
	int32_t playerId = 0;

	int32_t x;
	int32_t z;

	bool success = false;
};

class ChunkSendWorker {
public:
	~ChunkSendWorker();

	void start();
	void shutdown();

	void requestSend(ChunkSendRequest request);
	bool tryGetResult(ChunkSendResult& result);

private:
	void workerLoop();
	ChunkSendResult sendChunk(ChunkSendRequest request);

private:
	std::thread m_thread;
	bool m_running = false;

	std::mutex m_requestMutex;
	std::condition_variable m_requestCondition;
	std::queue<ChunkSendRequest> m_requests;

	std::mutex m_resultMutex;
	std::queue<ChunkSendResult> m_results;
};