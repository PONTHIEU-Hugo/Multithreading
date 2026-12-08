#ifndef WORKER
#define WORKER

#include <thread>
#include <atomic>
#include <functional>

class Scheduler;

class Worker
{
private:
	std::jthread m_Thread;
	std::atomic<bool> m_IsAwake;

public:
	Worker();
	~Worker();

	void WaitEnd() { if (m_Thread.joinable()) m_Thread.join(); }

private:
	void Loop(std::stop_token stopToken, Scheduler* pScheduler);
	void Run(Scheduler* pScheduler);

	friend Scheduler;
};

#endif // !WORKER