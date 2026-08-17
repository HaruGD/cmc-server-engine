#include "ChunkSaveWorker.hpp"

ChunkSaveWorker::~ChunkSaveWorker() {
	shutdown();
}

void ChunkSaveWorker::start() {
	{
		std::lock_guard lock(m_requestMutex);

		if (m_running) {
			return;
		}

		m_running = true;
	}

	m_thread = std::thread(
		&ChunkSaveWorker::workerLoop,
		this
	);
}

void ChunkSaveWorker::shutdown() {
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

void ChunkSaveWorker::requestSave(ChunkSaveRequest request) {
	{
		std::lock_guard lock(m_requestMutex);

		m_requests.push(std::move(request));
	}

	m_requestCondition.notify_one();
}

bool ChunkSaveWorker::tryGetResult(ChunkSaveResult& result) {
	std::lock_guard lock(m_resultMutex);

	if (m_results.empty()) {
		return false;
	}

	result = std::move(m_results.front());
	m_results.pop();

	return true;
}

void ChunkSaveWorker::workerLoop() {
	while (true) {
		ChunkSaveRequest request;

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

			request = std::move(m_requests.front());
			m_requests.pop();
		}

		ChunkSaveResult result = saveChunk(std::move(request));

		{
			std::lock_guard lock(m_resultMutex);

			m_results.push(std::move(result));
		}
	}
}

ChunkSaveResult ChunkSaveWorker::saveChunk(ChunkSaveRequest request) {
	// TODO:
	// snapshot serialize
	// disk write

	return {
		.x = request.x,
		.z = request.z,
		.revision = request.revision,
		.success = true
	};
}
