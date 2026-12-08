#ifndef SCHEDULER
#define SCHEDULER

#include <cstdint>
#include <queue>
#include <array>
#include <atomic>
#include <mutex>
#include <condition_variable>

struct Task;
#include "Worker.h"

constexpr uint8_t THREAD_NUMBER = 12;

class Scheduler
{
protected:
	std::atomic<bool> m_Run;
	std::queue<Task*> m_Tasks;

	std::mutex m_Mutex;
	std::condition_variable m_Condition;

	std::array<Worker, THREAD_NUMBER> m_Workers;

public:
	Scheduler();
	~Scheduler();

	Task* PullTask();
	void PushTask(Task* pTask);

private:
	friend Worker;
};

#endif