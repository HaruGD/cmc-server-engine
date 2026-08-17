#include "ChunkLoadWorker.hpp"
#include "World/Chunk/Chunk.hpp"

ChunkLoadWorker::~ChunkLoadWorker() {
	shutdown();
}

void ChunkLoadWorker::start() {
	if (m_running) {
		return;
	}

	m_running = true;

	m_thread = std::thread(
		&ChunkLoadWorker::workerLoop,
		this
	);
}

void ChunkLoadWorker::shutdown() {
	{
		std::lock_guard lock(m_requestMutex);

		if (!m_running) {
			return;
		}

		m_running = false;
	}

	m_requestCondition.notify_all();

	if (m_thread.joinable()) {
		m_thread.join();
	}
}

void ChunkLoadWorker::requestLoad(int32_t x, int32_t z) {
	{
		std::lock_guard lock(m_requestMutex);

		m_requests.push({.x = x, .z = z});
	}

	m_requestCondition.notify_one();
}

bool ChunkLoadWorker::tryGetResult(ChunkLoadResult& result) {
	{
		std::lock_guard lock(m_resultMutex);

		if (m_results.empty()) {
			return false;
		}

		result = std::move(m_results.front());
		m_results.pop();

		return true;
	}
}

void ChunkLoadWorker::workerLoop() {
	while (true) {
		ChunkLoadRequest request;

		{
			std::unique_lock lock(m_requestMutex);

			m_requestCondition.wait(
				lock,
				[this]() {
					return !m_requests.empty() || !m_running;
				}
			);

			if (!m_running && m_requests.empty()) {
				break;
			}

			request = m_requests.front();
			m_requests.pop();
		}

		ChunkLoadResult result = loadChunk(request);

		{
			std::lock_guard lock(m_resultMutex);
			m_results.push(std::move(result));
		}
	}
}

ChunkLoadResult ChunkLoadWorker::loadChunk(const ChunkLoadRequest& request) {
	auto chunk = std::make_unique<Chunk>(request.x, request.z, -64);

	// Chunk Generate or Load
	m_chunkGenerator.generate(*chunk);

	return {
		.x = request.x,
		.z = request.z,
		.chunk = std::move(chunk)
	};
}