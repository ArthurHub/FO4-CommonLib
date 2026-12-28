#pragma once

#include "RE/Bethesda/BSTArray.h"

namespace RE
{
	class TESIdleForm;

	class BGSAction;
	class TESObjectREFR;

	class IDLE_ANIM_ROOT;
	class TESObjectREFR;

	// The idles by their root: each root idle's behavior graph name (TESIdleForm::behaviorGraphName) keys one
	// IDLE_ANIM_ROOT, case-insensitively. Its members aren't mapped.
	class TESIdleManager
	{
	public:
		TESIdleManager() = delete;
		TESIdleManager(const TESIdleManager&) = delete;
		TESIdleManager& operator=(const TESIdleManager&) = delete;

		[[nodiscard]] static TESIdleManager* GetSingleton()
		{
			static REL::Relocation<TESIdleManager**> singleton{ REL::RelocationID(567608, 2689096, 567608, 4796382) };  // VR: checked
			return *singleton;
		}

		// The root of a behavior graph name, null for none (or a null or empty name).
		[[nodiscard]] IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* a_behaviorGraphName)
		{
			using func_t = decltype(&TESIdleManager::GetIdleAnimRoot);
			static REL::Relocation<func_t> func{ REL::RelocationID(483998, 2207270) };  // VR: tested
			return func(this, a_behaviorGraphName);
		}

		// Adds to a_roots the roots of the names the reference's GetBehaviorRootNameOverrides gives, each root once. True
		// when one of the names has a root, already in a_roots or not.
		bool GetIdleAnimRootOverrides(TESObjectREFR& a_ref, BSScrapArray<IDLE_ANIM_ROOT*>& a_roots)
		{
			using func_t = decltype(&TESIdleManager::GetIdleAnimRootOverrides);
			static REL::Relocation<func_t> func{ REL::RelocationID(124829, 2207271) };  // VR: tested
			return func(this, a_ref, a_roots);
		}

		/**
		* Whether the reference's idle tree has an idle for the action.
		*/
		[[nodiscard]] bool HasAction(const TESObjectREFR* a_ref, const BGSAction* a_action) const
		{
			using func_t = decltype(&TESIdleManager::HasAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(574403, 2207277) };  // VR: tested
			return func(this, a_ref, a_action);
		}

		// members
		std::uint64_t          unk00;                // 00
		std::uint8_t           idleAnimRoots[0x28];  // 08 - a string map: the IDLE_ANIM_ROOT of each behavior graph's name
		BSTArray<TESIdleForm*> loadedIdles;          // 30
	};
}
