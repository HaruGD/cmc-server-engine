#include "Common.h"
#include <thread>
#include <mutex>
#include <queue>
#include <condition_variable>
#include "World/Chunk/ChunkGenerator/ChunkGenerator.hpp"

class Chunk;

struct ChunkLoadRequest {
	int32_t x = 0;
	int32_t z = 0;
};

struct ChunkLoadResult {
	int32_t x = 0;
	int32_t z = 0;

	std::unique_ptr<Chunk> chunk;
};

class ChunkLoadWorker {
private:
	std::thread m_thread;

	bool m_running = false;

	std::mutex m_requestMutex;
	std::condition_variable m_requestCondition;
	std::queue<ChunkLoadRequest> m_requests;

	std::mutex m_resultMutex;
	std::queue<ChunkLoadResult> m_results;

	ChunkGenerator m_chunkGenerator;

private:
	void workerLoop();
	ChunkLoadResult loadChunk(const ChunkLoadRequest& request);

public:
	ChunkLoadWorker() = default;
	~ChunkLoadWorker();

	void start();
	void shutdown();

	void requestLoad(int32_t x, int32_t z);

	bool tryGetResult(ChunkLoadResult& result);
};