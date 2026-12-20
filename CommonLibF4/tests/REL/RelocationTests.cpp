#include <catch2/catch_test_macros.hpp>

#include "REL/Relocation.h"

namespace
{
	/**
	 * A result that isn't a plain value, so the caller gives it a place. Counts the ones alive.
	 */
	struct Result
	{
		explicit Result(int a_value) :
			value(a_value) { ++alive; }

		Result(const Result& a_rhs) :
			pad(a_rhs.pad), value(a_rhs.value) { ++alive; }

		~Result()
		{
			value = -1;
			--alive;
		}

		std::array<int, 32> pad{};
		int                 value;

		static inline int alive{ 0 };
	};

	struct Owner
	{
		Result Get(int a_add) const;

		int base{ 40 };
	};

	/**
	 * Owner::Get as the game's compiled code takes it: the object, the result's place, then the arguments.
	 */
	Result* get(const Owner* a_this, void* a_result, int a_add)
	{
		return new (a_result) Result(a_this->base + a_add);
	}
}

TEST_CASE("invoke: a member function's class result is whole, and the only one left", "[REL][Relocation]")
{
	const Owner owner;
	{
		const auto result = REL::invoke(REL::stl::unrestricted_cast<decltype(&Owner::Get)>(&get), &owner, 2);
		CHECK(result.value == 42);
		CHECK(Result::alive == 1);
	}
	CHECK(Result::alive == 0);
}
