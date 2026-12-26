#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hknpAllHitsCollector.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class bhkWorld;
	class hknpBSCharacterProxy;

	/**
	 * Collects what a character proxy touches in its casts.
	 */
	class __declspec(novtable) bhkCharacterPointCollector :
		public hknpAllHitsCollector  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterPointCollector };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterPointCollector };

		// members
		hknpBodyId                  bodyId;      // 3F0 - the character's own
		std::uint32_t               pad3F4;      // 3F4
		bhkCharacterPointCollector* other;       // 3F8 - the collector of the start points
		bhkWorld*                   world;       // 400
		BSTArray<std::byte>         collisions;  // 408 - 0x80 bytes each, 16-aligned: what handleCollisions works through; its size counts the elements
	};
	static_assert(sizeof(bhkCharacterPointCollector) == 0x420);

	/**
	 * The game's side of a hknpBSCharacterProxy, in place in a bhkCharProxyController.
	 */
	class __declspec(novtable) bhkCharacterProxy :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterProxy };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterProxy };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkCharacterProxy };

		// members
		hkRefPtr<hknpBSCharacterProxy> proxy;      // 010
		std::uint64_t                  pad018;     // 018
		bhkCharacterPointCollector     collector;  // 020
	};
	static_assert(sizeof(bhkCharacterProxy) == 0x440);
}
