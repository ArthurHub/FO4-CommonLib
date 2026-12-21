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

TEST_CASE("Relocation: a VariantID with no address keeps address 0, and a call names its binding", "[REL][Relocation]")
{
	// no address in any runtime: what VariantID(0, 0, vr) is on flat
	const REL::Relocation<void (*)()> missing{ REL::VariantID(0, 0, 0) };
	const auto                        line = std::source_location::current().line() - 1;
	CHECK(missing.address() == 0);
	CHECK(missing.where().line() == line);

	const REL::Relocation<std::uintptr_t> offset{ REL::VariantID(0, 0, 0), 0x10 };
	CHECK(offset.address() == 0);

	const auto message = REL::detail::no_address_message("RE::PlayerCharacter::SetWeaponShown", "1.11.240.0");
	CHECK(message.find("(RE::PlayerCharacter::SetWeaponShown)") != std::string::npos);
	CHECK(message.find("Game version: 1.11.240.0") != std::string::npos);
	CHECK(REL::detail::no_address_message("", "1.10.984.0").starts_with("A function this plugin calls has no address"));
}
