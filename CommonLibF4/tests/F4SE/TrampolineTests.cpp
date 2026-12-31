#include <catch2/catch_test_macros.hpp>

#include "F4SE/Trampoline.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <thread>

#include <Windows.h>

namespace
{
	using Fn = int (*)(int);

	// lea eax, [rcx+1]; ret
	constexpr std::array<std::uint8_t, 4> FUNCTION{ 0x8D, 0x41, 0x01, 0xC3 };
	constexpr std::size_t                 CALLER_AT{ 0x10 };
	constexpr std::size_t                 CALL_AT{ CALLER_AT + 4 };
	// sub rsp, 28h; call FUNCTION; add rsp, 28h; ret
	constexpr std::array<std::uint8_t, 14> CALLER{ 0x48, 0x83, 0xEC, 0x28, 0xE8, 0xE7, 0xFF, 0xFF, 0xFF, 0x48, 0x83, 0xC4, 0x28, 0xC3 };
	// sub rsp, 28h; call [rip+10h]; add rsp, 28h; ret; and the address the call reads
	constexpr std::size_t                  CALLER6_AT{ 0x40 };
	constexpr std::size_t                  CALL6_AT{ CALLER6_AT + 4 };
	constexpr std::array<std::uint8_t, 15> CALLER6{ 0x48, 0x83, 0xEC, 0x28, 0xFF, 0x15, 0x10, 0x00, 0x00, 0x00, 0x48, 0x83, 0xC4, 0x28, 0xC3 };
	constexpr std::size_t                  POINTER_AT{ CALL6_AT + 6 + 0x10 };
	constexpr std::size_t                  TRAMPOLINE_AT{ 0x100 };

	/**
	 * A page of code: a function that adds 1, a 5-byte and a 6-byte call of it, and room for a trampoline.
	 */
	class CodePage
	{
	public:
		CodePage() :
			_page(static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE)))
		{
			REQUIRE(_page);
			std::memcpy(_page, FUNCTION.data(), FUNCTION.size());
			std::memcpy(_page + CALLER_AT, CALLER.data(), CALLER.size());
			std::memcpy(_page + CALLER6_AT, CALLER6.data(), CALLER6.size());
			std::memcpy(_page + POINTER_AT, &_page, sizeof(_page));
			trampoline.set_trampoline(_page + TRAMPOLINE_AT, 64);
		}

		CodePage(const CodePage&) = delete;

		~CodePage() { VirtualFree(_page, 0, MEM_RELEASE); }

		CodePage& operator=(const CodePage&) = delete;

		[[nodiscard]] std::uintptr_t at(std::size_t a_offset) const { return reinterpret_cast<std::uintptr_t>(_page) + a_offset; }
		[[nodiscard]] int            run(std::size_t a_caller, int a_value) const { return reinterpret_cast<Fn>(at(a_caller))(a_value); }

		F4SE::Trampoline trampoline{ "test" };

	private:
		std::uint8_t* _page;
	};

	int hook(int a_value) { return a_value + 101; }
	int otherHook(int a_value) { return a_value + 201; }
}

TEST_CASE("Trampoline: write_call<5> redirects a call and returns where it went")
{
	CodePage page;
	REQUIRE(page.run(CALLER_AT, 1) == 2);

	CHECK(page.trampoline.write_call<5>(page.at(CALL_AT), &hook) == page.at(0));
	CHECK(page.run(CALLER_AT, 1) == 102);

	// a second hook of the call gets the first one's jump
	CHECK(page.trampoline.write_call<5>(page.at(CALL_AT), &otherHook) == page.at(TRAMPOLINE_AT));
	CHECK(page.run(CALLER_AT, 1) == 202);

	// a target it has a jump for takes no more room
	const auto used = page.trampoline.allocated_size();
	std::ignore = page.trampoline.write_call<5>(page.at(CALL_AT), &hook);
	CHECK(page.run(CALLER_AT, 1) == 102);
	CHECK(page.trampoline.allocated_size() == used);
}

TEST_CASE("Trampoline: write_branch<5> puts a jump over other code")
{
	CodePage page;
	std::ignore = page.trampoline.write_branch<5>(page.at(CALLER_AT), &hook);
	CHECK(page.run(CALLER_AT, 1) == 102);
}

TEST_CASE("Trampoline: write_call<6> redirects a call through an address")
{
	CodePage page;
	REQUIRE(page.run(CALLER6_AT, 1) == 2);
	std::ignore = page.trampoline.write_call<6>(page.at(CALL6_AT), &hook);
	CHECK(page.run(CALLER6_AT, 1) == 102);
}

TEST_CASE("Trampoline: a thread that runs the call as it is redirected reaches the old target or the new one")
{
	int wrong = 0;
	for (int round = 0; round < 200; ++round) {
		CodePage          page;
		std::atomic<bool> running{ false };
		std::atomic<bool> stop{ false };
		int               wrongHere = 0;
		std::thread       caller([&] {
            while (!stop) {
                const int result = page.run(CALLER_AT, 1);
                wrongHere += result != 2 && result != 102;
                running = true;
            }
        });
		while (!running) {
			std::this_thread::yield();
		}
		std::ignore = page.trampoline.write_call<5>(page.at(CALL_AT), &hook);
		const int after = page.run(CALLER_AT, 1);
		stop = true;
		caller.join();
		wrong += wrongHere;
		REQUIRE(after == 102);
	}
	CHECK(wrong == 0);
}
