#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class TESBoundObject;

	class BSNavmeshObstacleCoverData;

	/**
	 * A TESForm of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NavMeshObstacleCoverManager :
		public TESForm,                                           // 00
		public BSTSingletonImplicit<NavMeshObstacleCoverManager>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshObstacleCoverManager };
		static constexpr auto VTABLE{ VTABLE::NavMeshObstacleCoverManager };

		[[nodiscard]] static NavMeshObstacleCoverManager* GetSingleton()
		{
			using func_t = decltype(&NavMeshObstacleCoverManager::GetSingleton);
			static REL::Relocation<func_t> func{ REL::RelocationID(1308718, 2192470) };  // VR: tested
			return func();
		}

		/**
		 * The cover one part of a model gives where it stands on the navmesh; null for a model with none.
		 */
		[[nodiscard]] BSNavmeshObstacleCoverData* GetObstacleCoverData(const BSFixedString& a_model, std::uint32_t a_index)
		{
			using func_t = decltype(&NavMeshObstacleCoverManager::GetObstacleCoverData);
			static REL::Relocation<func_t> func{ REL::RelocationID(834246, 2196123) };  // VR: checked
			return func(this, a_model, a_index);
		}

		/**
		 * Whether an object cuts the navmesh where it lands: its form is flagged an obstacle (GetObstacle), or it has the keyword
		 * for it or power armor's.
		 */
		[[nodiscard]] bool IsObstacle(TESBoundObject* a_object)
		{
			using func_t = decltype(&NavMeshObstacleCoverManager::IsObstacle);
			static REL::Relocation<func_t> func{ REL::VariantID(982270, 2196120, 0x26CC60) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * The constructor. GetSingleton makes the one object.
		 */
		[[nodiscard]] NavMeshObstacleCoverManager* ctor()
		{
			using func_t = decltype(&NavMeshObstacleCoverManager::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(463901, 2196118, 0x26CBA0) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t unk21[0x2F];  // 21
	};
	static_assert(sizeof(NavMeshObstacleCoverManager) == 0x50);
}
