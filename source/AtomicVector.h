#ifndef AVECTOR
#define AVECTOR

#include <functional>
#include <tuple>
#include <mutex>

template <typename F, typename... Args>
struct AVector
{
	std::vector<std::function<std::any()>> tasks;
	std::mutex mutex;

	template <typename F, typename... Args>
	void add(F&& f, Args&&... a)
	{
		Task task(std::function <F> f, a);

		std::lock_guard<std::mutex> lock(mtx);
		tasks.emplace_back(std::move(task));
	}
};
struct Task
{
	std::function<F>(Args...) func;
	std::tuple<Args...> args;
	AVector(std::function<F(Args...)> f, Args... a) : func(std::move(f)), args(std::move(a)...)
	{};
	F execute()
	{
		if constexpr (std::is_void_v<R>)
		{
			std::apply(func, args);
			return {};                       
		}
		else
			return std::apply(func, args);    
	}
};
#endif