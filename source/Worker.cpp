#include "Worker.h"
#include "Scheduler.h"
#include "Task.h"
#include <iostream>

Worker::Worker()
{
}

Worker::~Worker()
{
	WaitEnd();
}

void Worker::WaitEnd()
{
	if (m_Thread.joinable()) m_Thread.join();
}

void Worker::Loop(std::stop_token stopToken, Scheduler* pScheduler)
{
	std::atomic<bool>* pAppRun = &pScheduler->m_Run;

	while (pAppRun->load() == true && stopToken.stop_requested() == false)
	{
		Task* pTask = pScheduler->PullTask();
		if (pTask == nullptr)
			break;
		(*pTask)();
		delete pTask;
		pScheduler->TaskDone();
	}
}

void Worker::Run(Scheduler* pScheduler)
{
	m_Thread = std::jthread([this, pScheduler](std::stop_token st) {
		this->Loop(st, pScheduler);
		});
}