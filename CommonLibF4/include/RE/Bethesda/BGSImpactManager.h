#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	struct BGSCombatImpactEvent;
	struct BGSFootstepEvent;

	// Two bodies that hit each other hard enough to be heard.
	struct BGSCollisionSoundEvent
	{
	public:
		// members
		std::uint32_t materialIDA;  // 00 - BGSMaterialType's
		std::uint32_t materialIDB;  // 04
		NiPoint3      position;     // 08
		float         severity;     // 14 - from a setting on, the louder sound of the impact data is played
	};
	static_assert(sizeof(BGSCollisionSoundEvent) == 0x18);

	// Plays the sounds and effects of things that hit each other, by the impact data sets of their materials.
	class __declspec(novtable) BGSImpactManager :
		public BSTEventSink<BGSFootstepEvent>,        // 00
		public BSTEventSink<BGSCombatImpactEvent>,    // 08
		public BSTEventSink<BGSCollisionSoundEvent>,  // 10
		public BSTSingletonSDM<BGSImpactManager>      // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSImpactManager };
		static constexpr auto VTABLE{ VTABLE::BGSImpactManager };

		// override
		virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent& a_event, BSTEventSource<BGSFootstepEvent>* a_source) override;              // 01
		virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent& a_event, BSTEventSource<BGSCombatImpactEvent>* a_source) override;      // 01
		virtual BSEventNotifyControl ProcessEvent(const BGSCollisionSoundEvent& a_event, BSTEventSource<BGSCollisionSoundEvent>* a_source) override;  // 01 - plays the sound of each material against the other, unless the pair was heard just before

		[[nodiscard]] static BGSImpactManager* GetSingleton()
		{
			static REL::Relocation<BGSImpactManager**> singleton{ REL::RelocationID(73076, 2691983, 73076, 4799276) };  // VR: tested
			return *singleton;
		}

		// members
		void*           collisionSoundHistory;  // 20 - a list of the material pairs heard and when
		BSTArray<void*> unk28;                  // 28
		std::uint32_t   unk40;                  // 40
		std::uint32_t   unk44;                  // 44
		std::uint32_t   unk48;                  // 48
		std::uint32_t   unk4C;                  // 4C - starts at 1
		std::uint16_t   unk50;                  // 50
	};
	static_assert(offsetof(BGSImpactManager, collisionSoundHistory) == 0x20);
	static_assert(sizeof(BGSImpactManager) == 0x58);

	/**
	 * Plays the sound of a_material against a_other for a_event; false when it played none. BGSImpactManager's
	 * ProcessEvent tries each order of the pair. The engine's own is in an anonymous namespace.
	 */
	inline bool PlayCollisionSound(BGSMaterialType& a_material, BGSMaterialType& a_other, BGSCollisionSoundEvent& a_event)
	{
		using func_t = decltype(&PlayCollisionSound);
		static REL::Relocation<func_t> func{ REL::RelocationID(704064, 2228530) };  // VR: checked
		return func(a_material, a_other, a_event);
	}
}
