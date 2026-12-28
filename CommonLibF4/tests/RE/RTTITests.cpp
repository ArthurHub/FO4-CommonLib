#include <catch2/catch_test_macros.hpp>

#include "RE/NetImmerse/NiRTTI.h"
#include "RE/RTTI.h"

namespace
{
	/**
	 * A class of the engine's, and one derived from it that no game has.
	 */
	struct Base
	{
		static constexpr REL::RelocationID RTTI{ 0, 0 };
		static constexpr REL::RelocationID Ni_RTTI{ 0, 0 };

		virtual ~Base() = default;

		[[nodiscard]] const RE::NiRTTI* GetRTTI() const { return reinterpret_cast<const RE::NiRTTI*>(rtti.data()); }

		std::array<void*, 2> rtti{ nullptr, nullptr };  // a NiRTTI with no base
	};

	struct Missing :
		public Base
	{};
}

TEST_CASE("netimmerse_cast: nothing is a class the running game lacks", "[RE][NiRTTI]")
{
	const Base object;
	CHECK(netimmerse_cast<const Missing*>(&object) == nullptr);
	CHECK(netimmerse_cast<const Missing*>(static_cast<const Base*>(nullptr)) == nullptr);
}

TEST_CASE("fallout_cast: null stays null for a class the running game lacks", "[RE][RTTI]")
{
	CHECK(RE::fallout_cast<Missing*>(static_cast<Base*>(nullptr)) == nullptr);
}
