#ifdef TASK

template<typename Function, typename ...argumentsTs>
inline void Task::SetMethod(Function&& function, argumentsTs&& ... args)
{
	method = [f = std::forward<Function>(function), ...a = std::forward<argumentsTs>(args)]()
		mutable {
		std::invoke(f, a...);
		};
}

#endif