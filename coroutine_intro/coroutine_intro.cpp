// coroutine_intro.cpp : Defines the entry point for the application.
//

#include "coroutine_intro.h"
#include <coroutine>
#include <iostream>
#include <stdexcept>
#include <thread>

using namespace std;

static auto switch_to_new_thread(std::jthread& out)
{
	struct awaitable
	{
		std::jthread* p_out;

		bool await_ready() { return false; }
		void await_suspend(std::coroutine_handle<> h)
		{
			std::jthread& out = *p_out;
			if (out.joinable())
				throw std::runtime_error("Output jthread parameter not empty");
			out = std::jthread([h] { h.resume(); });
			// Potential undifined behavior: accessing potentially destroyed *this
			// std::cout << "New thread ID: " << p_out->get_id() << std::endl;
			std::cout << "New thread ID: " << out.get_id() << std::endl; // this is ok
		}
		void await_resume() {}
	};
	return awaitable{ &out };
}

struct task
{
	struct promise_type
	{
		task get_return_object() { return {}; }
		std::suspend_never initial_suspend() { return {}; }
		std::suspend_never final_suspend() noexcept { return {}; }
		void return_void() {}
		void unhandled_exception() {}
	};
};

static task resuming_on_new_thread(std::jthread& out)
{
	cout << "Coroutine started on thread: " << std::this_thread::get_id() << endl;
	co_await switch_to_new_thread(out);
	// awaiter destroyed here
	cout << "Coroutine resumed on thread: " << std::this_thread::get_id() << endl;
}

int main()
{
	std::jthread out;
	resuming_on_new_thread(out);
	return 0;
}
