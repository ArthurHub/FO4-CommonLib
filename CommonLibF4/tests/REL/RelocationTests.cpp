#include <catch2/catch_test_macros.hpp>
#include <catch2/interfaces/catch_interfaces_capture.hpp>

#include "REL/Relocation.h"
#include "Runtimes.h"

#include <cstdint>
#include <type_traits>

#include <Windows.h>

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

	// Each use of an address no game has is in a function of its own, whose name the stop has to give.
	void useByCall()
	{
		static REL::Relocation<void (*)()> function{ REL::RelocationID(0, 0) };
		function();
	}

	void useByVariantCall()
	{
		static REL::Relocation<void (*)()> function{ REL::VariantID(0, 0, 0) };
		function();
	}

	void useByMemberCall()
	{
		const Compiled                                    object;
		static REL::Relocation<decltype(&Compiled::Get8)> function{ REL::VariantOffset(0, 0, 0) };
		std::ignore = function(&object, 1);
	}

	void useByDereference()
	{
		static REL::Relocation<int*> data{ REL::RelocationID(0, 0), 0x10 };
		*data = 1;
	}

	void useByArrow()
	{
		static REL::Relocation<Owner*> data{ REL::VariantID(0, 0, 0) };
		data->base = 1;
	}

	void useByGet()
	{
		static REL::Relocation<int*> data{ REL::VariantOffset(0, 0, 0) };
		std::ignore = data.get();
	}

	void useByAssigned()
	{
		REL::Relocation<int*> data;
		data = REL::VariantID(0, 0, 0);
		std::ignore = data.get();
	}

	void useByWrite()
	{
		REL::Relocation<std::uintptr_t> site{ REL::RelocationID(0, 0), 0x10 };
		site.write_fill(REL::NOP, 5);
	}

	void useByWriteCall()
	{
		REL::Relocation<std::uintptr_t> site{ REL::VariantID(0, 0, 0), 0x10 };
		site.write_call<5>(&useByCall);
	}

	void useByWriteVirtual()
	{
		REL::Relocation<std::uintptr_t> vtable{ REL::RelocationID(0, 0) };
		vtable.write_vfunc(1, &useByCall);
	}

	struct Vtabled
	{
		static constexpr std::array<REL::RelocationID, 1> VTABLE{ REL::RelocationID(0, 0) };

		void* vtable{ nullptr };
	};

	// Writes to a plain address, which was 0x10 past one the game lacks: the stop can only name the place.
	void writeBytes()
	{
		REL::safe_write(REL::RelocationID(0, 0).address() + 0x10, std::uint32_t{ 1 });
	}

	void writeFill()
	{
		REL::safe_fill(REL::RelocationID(0, 0).address() + 0x10, REL::NOP, 5);
	}

	void writeCall()
	{
		F4SE::GetTrampoline().write_call<5>(REL::RelocationID(0, 0).address() + 0x10, &useByCall);
	}

	void writeBranch()
	{
		F4SE::GetTrampoline().write_branch<6>(REL::RelocationID(0, 0).address() + 0x10, &useByCall);
	}

	struct MissingUse
	{
		const char* name;
		void (*use)();
		const char* named{ name };  // what the stop names
	};

	constexpr MissingUse MISSING_USES[]{
		{ "useByCall", &useByCall },
		{ "useByVariantCall", &useByVariantCall },
		{ "useByMemberCall", &useByMemberCall },
		{ "useByDereference", &useByDereference },
		{ "useByArrow", &useByArrow },
		{ "useByGet", &useByGet },
		{ "useByAssigned", &useByAssigned },
		{ "useByWrite", &useByWrite },
		{ "useByWriteCall", &useByWriteCall },
		{ "useByWriteVirtual", &useByWriteVirtual },
		{ "writeBytes", &writeBytes, "writes to (0x10)" },
		{ "writeFill", &writeFill, "writes to (0x10)" },
		{ "writeCall", &writeCall, "writes to (0x10)" },
		{ "writeBranch", &writeBranch, "writes to (0x10)" },
	};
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

TEST_CASE("Relocation: a missing address is 0 in every form and records its binding", "[REL][Relocation]")
{
	// no address in any runtime: what an ID or offset of 0 is in the game that lacks it
	const auto isMissing = [](const auto& a_relocation, std::source_location a_here = std::source_location::current()) {
		CHECK(a_relocation.address() == 0);
		CHECK(a_relocation.where().line() == a_here.line());
	};
	isMissing(REL::Relocation<int*>{ REL::RelocationID(0, 0) });
	isMissing(REL::Relocation<int*>{ REL::RelocationID(0, 0), 0x10 });
	isMissing(REL::Relocation<int*>{ REL::RelocationID(0, 0), REL::Offset(0x10) });
	isMissing(REL::Relocation<int*>{ REL::RelocationID(0, 0), REL::VariantOffset(0x10, 0x10, 0x10) });
	isMissing(REL::Relocation<int*>{ REL::VariantID(0, 0, 0) });
	isMissing(REL::Relocation<int*>{ REL::VariantID(0, 0, 0), 0x10 });
	isMissing(REL::Relocation<int*>{ REL::VariantOffset(0, 0, 0) });
	isMissing(REL::Relocation<int*>{ std::uintptr_t{ 0 } });
	isMissing(REL::Relocation<void (*)()>{ REL::VariantID(0, 0, 0) });
}

TEST_CASE("Relocation: an address the game has is that and its offset", "[REL][Relocation]")
{
	const auto base = REL::Module::get().base();
	CHECK(REL::Relocation<int*>{ REL::ID(1), 0x10 }.address() == base + 0x10);
	CHECK(REL::Relocation<int*>{ REL::ID(1), REL::VariantOffset(1, 2, 3, 4) }.address() == base + Tests::forGame(1, 2, 4, 3));
	CHECK(REL::Relocation<int*>{ REL::Offset(0x20) }.address() == base + 0x20);

	const REL::Relocation<int*> vrOnly{ REL::VariantID(0, 0, 0x3000), -0x8 };
	CHECK(vrOnly.address() == (REL::Module::IsVR() ? base + 0x2FF8 : 0));
}

TEST_CASE("Relocation: an assigned ID records the line that assigns it", "[REL][Relocation]")
{
	const auto                  base = REL::Module::get().base();
	REL::Relocation<int*>       relocation;
	const REL::Relocation<int*> made{ REL::Offset(0x10) };

	relocation = REL::Offset(0x20);
	CHECK(relocation.where().line() == std::source_location::current().line() - 1);
	CHECK(relocation.address() == base + 0x20);
	relocation = REL::RelocationID(0, 0);
	CHECK(relocation.where().line() == std::source_location::current().line() - 1);
	CHECK(relocation.address() == 0);
	relocation = made;
	CHECK(relocation.where().line() == made.where().line());
	relocation = base;
	CHECK(relocation.address() == base);
}

TEST_CASE("Relocation: using a missing address stops the process and names the binding", "[REL][Relocation]")
{
	// the uses run one a process, each in this same test: the variable tells the child which
	constexpr auto variable = "COMMONLIB_TEST_MISSING_USE";

	char name[32]{};
	if (GetEnvironmentVariableA(variable, name, sizeof(name))) {
		std::ranges::find(MISSING_USES, std::string_view(name), &MissingUse::name)->use();
		FAIL("the use did not stop the process");
	}

	char exe[MAX_PATH]{};
	REQUIRE(GetModuleFileNameA(nullptr, exe, sizeof(exe)) != 0);
	const auto command = std::format(R"(""{}" "{}" 2>&1")", exe, Catch::getResultCapture().getCurrentTestName());

	for (const auto& use : MISSING_USES) {
		INFO("use: " << use.name);
		SetEnvironmentVariableA(variable, use.name);
		std::FILE* const child = _popen(command.c_str(), "r");
		SetEnvironmentVariableA(variable, nullptr);
		REQUIRE(child != nullptr);

		std::string output;
		char        part[256];
		while (std::fgets(part, sizeof(part), child)) {
			output += part;
		}
		INFO("output: " << output);
		CHECK(_pclose(child) != 0);
		CHECK(output.find("This version of the game has no address") != std::string::npos);
		CHECK(output.find(use.named) != std::string::npos);
		CHECK(output.find("Game version: " + REL::Module::get().version().string()) != std::string::npos);
	}
}

TEST_CASE("safe_write, safe_fill: an address there is is written to", "[REL][Relocation]")
{
	std::array<std::uint8_t, 4> memory{ 1, 2, 3, 4 };
	REL::safe_write(reinterpret_cast<std::uintptr_t>(memory.data()), std::uint8_t{ 9 });
	REL::safe_fill(reinterpret_cast<std::uintptr_t>(memory.data() + 2), REL::NOP, 2);
	CHECK(memory == std::array<std::uint8_t, 4>{ 9, 2, REL::NOP, REL::NOP });
}

TEST_CASE("emplace_vtable: with no game an object keeps the vtable it has", "[REL]")
{
	Vtabled object;
	CHECK_FALSE(REL::stl::emplace_vtable(&object));
	CHECK(object.vtable == nullptr);
}

TEST_CASE("no_address_message: names the binding and the game version", "[REL][Relocation]")
{
	const auto message = REL::detail::no_address_message("RE::PlayerCharacter::SetWeaponShown", "1.11.240.0");
	CHECK(message.find("(RE::PlayerCharacter::SetWeaponShown)") != std::string::npos);
	CHECK(message.find("Game version: 1.11.240.0") != std::string::npos);
	CHECK(REL::detail::no_address_message("", "1.10.984.0").starts_with("This version of the game has no address for something this plugin uses.\n"));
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
