#include "Scheduler.h"
#include "Task.h"

Scheduler::Scheduler()
{
	m_Run.store(true);
	for (int i = 0; i < THREAD_NUMBER; i++)
		m_Workers[i].Run(this);
}

Scheduler::~Scheduler()
{
	{
		std::unique_lock<std::mutex> lock(m_Mutex);
		m_Run.store(false);
	}

	m_ConditionPushPull.notify_all();
	for (int i = 0; i < THREAD_NUMBER; i++)
		m_Workers[i].WaitEnd();

	while(m_Tasks.empty() == false)
	{
		delete m_Tasks.front();
		m_Tasks.pop();
	}
}

Task* Scheduler::PullTask()
{
	std::unique_lock<std::mutex> lock(m_Mutex);
	m_ConditionPushPull.wait(lock, [this] { return m_Tasks.empty() == false || m_Run.load() == false; });

	if (m_Tasks.empty() == true)
		return nullptr;

	Task* pTask = m_Tasks.front();
	m_Tasks.pop();
	m_ConditionPushPull.notify_one();
	return pTask;
}

void Scheduler::PushTask(Task* pTask)
{
	{
		std::unique_lock<std::mutex> lock(m_Mutex);
		m_Tasks.push(pTask);
		m_Processing++;
	}
	m_ConditionPushPull.notify_one();
}

void Scheduler::TaskDone()
{
	bool allDone = false;
	{
		std::unique_lock<std::mutex> lock(m_Mutex);
		m_Processing--;
		allDone = m_Processing == 0;
	}
	if(allDone == true)
		m_ConditionAllDone.notify_all();
}

void Scheduler::WaitForEnd()
{
	std::unique_lock<std::mutex> lock(m_Mutex);
	m_ConditionAllDone.wait(lock, [this] { return m_Processing == 0; });
}
