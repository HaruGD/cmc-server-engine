#include "ChunkSendWorker.hpp"
#include "World/Chunk/ChunkSerializer/ChunkSerializer.hpp"
#include "Network/Protocol/Factory/PacketFactory.hpp"
#include "Network/Session/Session.hpp"

ChunkSendWorker::~ChunkSendWorker() {
	shutdown();
}

void ChunkSendWorker::start() {
	{
		std::lock_guard lock(m_requestMutex);

		if (m_running) {
			return;
		}

		m_running = true;
	}

	m_thread = std::thread(
		&ChunkSendWorker::workerLoop,
		this
	);
}

void ChunkSendWorker::shutdown() {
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

void ChunkSendWorker::requestSend(ChunkSendRequest request) {
	{
		std::lock_guard lock(m_requestMutex);

		m_requests.push(std::move(request));
	}

	m_requestCondition.notify_one();
}

bool ChunkSendWorker::tryGetResult(ChunkSendResult& result) {
	std::lock_guard lock(m_resultMutex);

	if (m_results.empty()) {
		return false;
	}

	result = std::move(m_results.front());
	m_results.pop();

	return true;
}

void ChunkSendWorker::workerLoop() {
	while (true) {
		ChunkSendRequest request;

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

		ChunkSendResult result = sendChunk(std::move(request));

		{
			std::lock_guard lock(m_resultMutex);

			m_results.push(std::move(result));
		}
	}
}

ChunkSendResult ChunkSendWorker::sendChunk(ChunkSendRequest request) {
	auto session = request.session.lock();

	if (!session) {
		return {
			.playerId = request.playerId,
			.x = request.x,
			.z = request.z,
			.success = false
		};
	}

	auto serialized = ChunkSerializer::serialize(request.snapshot);
	auto packet = PlayPacketFactory::createChunkDataAndUpdateLight(serialized);

	session->sendPacket(std::move(packet));

	return {
		.playerId = request.playerId,
		.x = request.x,
		.z = request.z,
		.success = true
	};
}
