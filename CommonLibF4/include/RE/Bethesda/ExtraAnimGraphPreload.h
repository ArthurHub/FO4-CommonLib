#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	class TESRace;

	/**
	 * The `kAnimGraphPreload` extra data.
	 */
	class __declspec(novtable) ExtraAnimGraphPreload :
		public BSExtraData,                       // 00
		public SimpleAnimationGraphManagerHolder  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAnimGraphPreload };
		static constexpr auto VTABLE{ VTABLE::ExtraAnimGraphPreload };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAnimGraphPreload };

		/**
		 * Lets go of the preloaded weapon animations and asks for those of a_actor's weapons now.
		 */
		void ReloadWeaponGraph(Actor& a_actor)
		{
			using func_t = decltype(&ExtraAnimGraphPreload::ReloadWeaponGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(393711, 2191467) };  // VR: checked
			return func(this, a_actor);
		}

		// members
		BSTArray<BSTSmallArray<SubgraphHandle, 2>> subGraphHandles;                  // 30
		std::uint8_t                               defaultIdleManagerRoots[0x38];    // 48 - a queue
		std::uint8_t                               weaponIdleManagerRoots[0x38];     // 80
		std::uint8_t                               furnitureIdleManagerRoots[0x38];  // B8
		BSTSmallArray<SubgraphIdentifier, 2>       defaultSubGraphID;                // F0
		BSTSmallArray<SubgraphIdentifier, 2>       weaponSubGraphID;                 // 110
		BSTSmallArray<SubgraphIdentifier, 2>       furnitureSubGraphID;              // 130
		ObjectRefHandle                            furniture;                        // 150
		bool                                       initialGraphsSet;                 // 154
		bool                                       furnitureGraphSet;                // 155
		bool                                       unk156;                           // 156
		TESRace*                                   race;                             // 158
		ActorHandle                                actor;                            // 160
		bool                                       unk164;                           // 164
	};
	static_assert(sizeof(ExtraAnimGraphPreload) == 0x168);
}
