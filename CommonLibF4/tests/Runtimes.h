#pragma once

#include <catch2/catch_test_macros.hpp>

#include "REL/Module.h"

#include <array>
#include <cstddef>
#include <memory>
#include <utility>

// What a test needs to check a value that differs between the games. ctest runs the suite once as each game version the
// build supports (COMMONLIB_NO_GAME_VERSION, see REL::NO_GAME), so one line with four values checks all of them.
namespace Tests
{
	/**
	 * Of a value for each game, the one of the game this process pretends to be. It goes by the version alone, as how REL
	 * tells the runtimes apart is part of what the tests check.
	 */
	template <class T>
	[[nodiscard]] T forGame(T a_1_10_163, T a_1_10_984, T a_1_11_240, T a_vr)
	{
		const std::array<std::pair<REL::Version, T>, 4> values{ {
			{ { 1, 10, 163 }, a_1_10_163 },
			{ { 1, 10, 984 }, a_1_10_984 },
			{ { 1, 11, 240 }, a_1_11_240 },
			{ { 1, 2, 72 }, a_vr },
		} };
		const auto                                      version = REL::Module::get().version();
		for (const auto& [game, value] : values) {
			if (version == game) {
				return value;
			}
		}
		FAIL("the tests have no values for " << version.string());
		return {};
	}

	/**
	 * Where Class::GetMember finds a member, counted from the object's start. Nothing is read or written: the object is
	 * only an address.
	 */
	template <class Class, class Owner, class T>
	[[nodiscard]] std::ptrdiff_t offsetOf(T Owner::*a_member)
	{
		alignas(0x10) static std::byte memory[0x9000]{};  // more than the largest, GameVM

		auto* const object = reinterpret_cast<Class*>(memory);
		const auto  offset = reinterpret_cast<const std::byte*>(std::addressof(object->GetMember(a_member))) - memory;
		CHECK(reinterpret_cast<const std::byte*>(std::addressof(std::as_const(*object).GetMember(a_member))) - memory == offset);
		return offset;
	}
}
