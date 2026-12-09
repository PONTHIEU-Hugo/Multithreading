#ifndef TASK
#define TASK

#include <functional>
#include <utility>

struct Task
{
	using ftype_t = std::function<void(void)>;


private:
	ftype_t method;

public:
	Task() = default;

	void SetMethod(ftype_t function)
	{ 
		method = (function);
	}

	void operator()()
	{
		if (method)
			method();
	}
};

#include "Task.inl"

#endif // !TASK