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


template <typename T>
class AVector
{
	std::vector<T> vector;
	std::mutex mutex;

public:
	void Push_Back(const T& value)
	{
		std::lock_guard<std::mutex> lock(mutex);
		vector.push_back(value);
	}
	void Pop_Back()
	{
		std::lock_guard<std::mutex> lock(mutex);
		vector.pop_back();
	}
	void Erase(int index)
	{
		std::lock_guard<std::mutex> lock(mutex);
		vector.erase(vector.begin() + index);
	}
	void Clear()
	{
		std::lock_guard<std::mutex> lock(mutex);
		vector.clear();
	}
	T* Data()
	{
		std::lock_guard<std::mutex> lock(mutex);
		if (vector.size() == 0)
			return new T();
		return vector.data();
	}
	const T& Get(int index)
	{
		std::lock_guard<std::mutex> lock(mutex);
		if (index >= vector.size())
			return T();
		return vector[index];
	}

	void Set(int index,const T& value)
	{
		std::lock_guard<std::mutex> lock(mutex);
		if (index >= vector.size())
			return;
		vector[index] = value;
	}
	size_t Size()
	{
		std::lock_guard<std::mutex> lock(mutex);
		return vector.size();
	}

};
#endif
