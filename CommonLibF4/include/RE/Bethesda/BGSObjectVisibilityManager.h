#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class TESObjectREFR;

	/**
	 * The references that hide an actor from sight without blocking it, bushes and the like: GatherDetectionFormulaData counts those
	 * between the eyes and the target.
	 */
	class __declspec(novtable) __declspec(empty_bases) BGSObjectVisibilityManager :
		public TESForm,                                          // 00
		public BSTSingletonImplicit<BGSObjectVisibilityManager>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSObjectVisibilityManager };
		static constexpr auto VTABLE{ VTABLE::BGSObjectVisibilityManager };

		// the box of a base object that hides what is behind it
		struct ObjectVisibilityData
		{
		public:
			// members
			NiPoint3 minPoint;  // 00
			NiPoint3 maxPoint;  // 0C
		};
		static_assert(sizeof(ObjectVisibilityData) == 0x18);

		// that box, for a reference in the world
		struct alignas(0x10) ReferenceBox
		{
		public:
			// members
			std::uint32_t unk00;       // 00
			NiMatrix3     rotation;    // 10
			NiPoint3      center;      // 40
			NiPoint3      halfExtent;  // 4C
			std::uint64_t unk58;       // 58
			float         radius;      // 60 - of the sphere around it
		};
		static_assert(sizeof(ReferenceBox) == 0x70);

		[[nodiscard]] static BGSObjectVisibilityManager* GetSingleton()
		{
			using func_t = decltype(&BGSObjectVisibilityManager::GetSingleton);
			static REL::Relocation<func_t> func{ REL::RelocationID(1229449, 2192469) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(1445067, 2194274, 0x1C1160) };  // VR: tested
			return func(this, a_start, a_end, a_max);
		}

		/**
		 * The constructor, which the engine calls on its own object at the start of the game.
		 */
		[[nodiscard]] BGSObjectVisibilityManager* ctor()
		{
			using func_t = decltype(&BGSObjectVisibilityManager::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(584591, 2194267, 0x1C08B0) };  // VR: checked
			return func(this);
		}

		// members
		BSTHashMap<std::uint32_t, ObjectVisibilityData> objectVisibility;  // 20 - by the base object's form ID
		BSTHashMap<ObjectRefHandle, ReferenceBox>       referenceBoxes;    // 50 - of the attached references whose base object has one
	};
	static_assert(sizeof(BGSObjectVisibilityManager) == 0x80);
}
