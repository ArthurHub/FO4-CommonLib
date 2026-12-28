#include <catch2/catch_test_macros.hpp>

#include "REL/Relocation.h"
#include "Runtimes.h"

#include <cstdint>
#include <type_traits>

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

	// trivial structs a free function returns in rax, and a member function through a place after `this`
	struct Small4
	{
		std::int32_t value;
	};
	static_assert(sizeof(Small4) == 4 && std::is_trivially_copyable_v<Small4>);

	struct Small8
	{
		std::int32_t low;
		std::int32_t high;
	};
	static_assert(sizeof(Small8) == 8 && std::is_trivially_copyable_v<Small8>);

	enum class Kind : std::int32_t
	{
		kNone,
		kSome
	};

	/**
	 * Compiled by MSVC as the game's functions are: its members return Small4 and Small8 through a place in rdx, its
	 * static one in rax. noinline keeps them real calls through the addresses REL is given.
	 */
	struct Compiled
	{
		__declspec(noinline) Small4 Get4(std::int32_t a_add) const { return { base + a_add }; }
		__declspec(noinline) Small8 Get8(std::int32_t a_add) const { return { base, base + a_add }; }
		__declspec(noinline) Kind GetKind() const { return base ? Kind::kSome : Kind::kNone; }

		__declspec(noinline) static Small4 Make4(std::int32_t a_value) { return { a_value }; }

		std::int32_t base{ 40 };
	};

	__declspec(noinline) Small8 free8(const Compiled* a_this, std::int32_t a_add)
	{
		return { a_this->base, a_add };
	}

	/**
	 * A virtual returning a trivial 8-byte struct, the case RelocateVirtual has to call with a place after `this`.
	 */
	struct Virtual
	{
		virtual Small8 Get8(std::int32_t a_add) const { return { base, base + a_add }; }  // 00
		virtual ~Virtual() = default;                                                     // 01

		std::int32_t base{ 7 };
	};

	// a member returning a class or union takes the place path whatever its size; anything else is called as declared
	static_assert(REL::detail::invokes_with_result_place_v<decltype(&Compiled::Get4)>);
	static_assert(REL::detail::invokes_with_result_place_v<decltype(&Compiled::Get8)>);
	static_assert(REL::detail::invokes_with_result_place_v<Small4 (Compiled::*)() noexcept>);
	static_assert(REL::detail::invokes_with_result_place_v<decltype(&Owner::Get)>);
	static_assert(!REL::detail::invokes_with_result_place_v<decltype(&Compiled::GetKind)>);
	static_assert(!REL::detail::invokes_with_result_place_v<int (Compiled::*)() const>);
	static_assert(!REL::detail::invokes_with_result_place_v<const char* (Compiled::*)(int)>);
	static_assert(!REL::detail::invokes_with_result_place_v<void (Compiled::*)()>);
	static_assert(!REL::detail::invokes_with_result_place_v<decltype(&Compiled::Make4)>);  // static: a plain function pointer
	static_assert(!REL::detail::invokes_with_result_place_v<decltype(&free8)>);
	static_assert(!REL::detail::invokes_with_result_place_v<Result* (*)(const Owner*, void*, int)>);
	static_assert(REL::detail::member_returns_through_place_v<Small4>);
	static_assert(!REL::detail::member_returns_through_place_v<Kind>);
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

TEST_CASE("invoke: a member function's trivial 4- and 8-byte results come through a place after this", "[REL][Relocation]")
{
	const Compiled compiled;
	CHECK(REL::invoke(&Compiled::Get4, &compiled, 2).value == 42);
	const auto eight = REL::invoke(&Compiled::Get8, &compiled, 3);
	CHECK(eight.low == 40);
	CHECK(eight.high == 43);
	CHECK(REL::invoke(&Compiled::GetKind, &compiled) == Kind::kSome);
}

TEST_CASE("invoke: free and static functions keep the compiler's own return rule", "[REL][Relocation]")
{
	const Compiled compiled;
	CHECK(REL::invoke(&Compiled::Make4, 5).value == 5);
	const auto eight = REL::invoke(&free8, &compiled, 9);
	CHECK(eight.low == 40);
	CHECK(eight.high == 9);
}

TEST_CASE("RelocateVirtual: a trivial 8-byte result comes through a place after this", "[REL][Relocation]")
{
	const Virtual object;
	const auto    eight = REL::RelocateVirtual<decltype(&Virtual::Get8)>(0, 0, &object, 5);
	CHECK(eight.low == 7);
	CHECK(eight.high == 12);
}

TEST_CASE("Relocate: the running game's value", "[REL][Relocation]")
{
	CHECK(REL::Relocate(1, 2, 3) == Tests::forGame(1, 2, 2, 3));
	CHECK(REL::Relocate(1, 2) == Tests::forGame(1, 2, 2, 1));  // VR has 1.10.163's
}

TEST_CASE("RelocateMember: flat has one offset, VR its own", "[REL][Relocation]")
{
	std::array<std::int32_t, 4> object{ 10, 11, 12, 13 };
	CHECK(REL::RelocateMember<std::int32_t>(&object, 0x4, 0xC) == Tests::forGame(11, 11, 11, 13));
	CHECK(REL::RelocateMember<std::int32_t>(&object, 0x8) == 12);

	REL::RelocateMember<std::int32_t>(&object, 0x4, 0xC) = 20;
	CHECK(object[Tests::forGame(1, 1, 1, 3)] == 20);
}

TEST_CASE("RelocateMemberIfNewer: the offset changes from the version on", "[REL][Relocation]")
{
	const std::array<std::int32_t, 2> object{ 10, 11 };
	CHECK(REL::RelocateMemberIfNewer<const std::int32_t>(REL::Version{ 1, 10, 984 }, &object, 0x0, 0x4) == Tests::forGame(10, 11, 11, 10));
	CHECK(REL::RelocateMemberIfNewer<const std::int32_t>(REL::Version{ 1, 11, 137 }, &object, 0x0, 0x4) == Tests::forGame(10, 10, 11, 10));
}

TEST_CASE("RelocateVirtual: flat has one slot, VR its own", "[REL][Relocation]")
{
	struct Slots
	{
		virtual int First() const { return 1; }   // 00
		virtual int Second() const { return 2; }  // 01
	};

	const Slots object;
	CHECK(REL::RelocateVirtual<decltype(&Slots::First)>(0, 1, &object) == Tests::forGame(1, 1, 1, 2));
}
