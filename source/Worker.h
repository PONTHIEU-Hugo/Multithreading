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

public:
	Worker();
	~Worker();

	void WaitEnd();

private:
	void Loop(std::stop_token stopToken, Scheduler* pScheduler);
	void Run(Scheduler* pScheduler);

	friend Scheduler;
};

#endif // !WORKER