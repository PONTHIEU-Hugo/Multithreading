#ifndef AVECTOR
#define AVECTOR

#include <functional>
#include <tuple>
#include <mutex>


/* exemple du Atomic Vector
   AVector av;
   av.add([&classPerso]() { classPerso.fonction(); });
   av.add([&classPerso]() { classPerso.fonction(arg); });
   av.add([&classPerso]() { classPerso.fonction(arg1,arg2); });

   av.executeAll();
   */

struct AVector
{
	std::vector<std::function<void()>> tasks;
	std::mutex mutex;

	template <typename F, typename... Args>
	void add(F&& f, Args&&... args)
	{
		std::lock_guard<std::mutex> lock(mutex);
		tasks.emplace_back([f = std::forward<F>(f), ...args = std::forward<Args>(args)]() mutable {f(std::move(args)...); });
	}

	void executeAll()
	{
		std::vector<std::function<void()>> toExecute;

		{
			std::lock_guard<std::mutex> lock(mutex);
			toExecute.swap(tasks);
		}
		for (auto& task : toExecute) {
			task(); 
		}
	}
};
#endif