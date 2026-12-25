#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class NiPoint3;
	class TESObjectREFR;

	/**
	 * A TESForm of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSObjectVisibilityManager :
		public TESForm,                                          // 00
		public BSTSingletonImplicit<BGSObjectVisibilityManager>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSObjectVisibilityManager };
		static constexpr auto VTABLE{ VTABLE::BGSObjectVisibilityManager };

		[[nodiscard]] static BGSObjectVisibilityManager* GetSingleton()
		{
			using func_t = decltype(&BGSObjectVisibilityManager::GetSingleton);
			static REL::Relocation<func_t> func{ REL::RelocationID(1229449, 2192469) };  // VR: checked
			return func();
		}

		/**
		 * Adds a reference that can block sight.
		 */
		void AddReference(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&BGSObjectVisibilityManager::AddReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(10580, 2194272) };  // VR: checked
			return func(this, a_ref);
		}

		void RemoveReference(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&BGSObjectVisibilityManager::RemoveReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1099652, 2194273) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * How many of the manager's references lie between two points, at most a_max.
		 */
		[[nodiscard]] std::uint32_t CalculateVisibilityCount(const NiPoint3& a_start, const NiPoint3& a_end, std::uint32_t a_max)
		{
			using func_t = decltype(&BGSObjectVisibilityManager::CalculateVisibilityCount);
			static REL::Relocation<func_t> func{ REL::VariantID(1445067, 2194274, 0x1C1160) };  // VR: checked
			return func(this, a_start, a_end, a_max);
		}

		// members
		std::uint8_t unk21[0x5F];  // 21
	};
	static_assert(sizeof(BGSObjectVisibilityManager) == 0x80);
}
