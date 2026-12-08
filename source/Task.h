#ifndef TASK
#define TASK

#include <functional>
#include <utility>

struct Task
{
private:
	std::function<void()> method;

public:
	Task() = default;

	template <typename Function, typename ... argumentsTs>
	void SetMethod(Function&& function, argumentsTs&& ... args);

	void operator()()
	{
		if (method)
			method();
	}
};

#include "Task.inl"

#endif // !TASK