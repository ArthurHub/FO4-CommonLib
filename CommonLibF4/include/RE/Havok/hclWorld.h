#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclWorld :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclWorld };
		static constexpr auto VTABLE{ VTABLE::hclWorld };

		/**
		 * Queues the simulation of the world's cloths for a step of a_timeStep seconds.
		 */
		void addClothJobs(void* a_jobQueue, std::int32_t a_unk2, float a_timeStep, void* a_unk4, void* a_jobs)
		{
			using func_t = decltype(&hclWorld::addClothJobs);
			static REL::Relocation<func_t> func{ REL::RelocationID(1469635, 2278751) };  // VR: checked
			return func(this, a_jobQueue, a_unk2, a_timeStep, a_unk4, a_jobs);
		}

		// members
		std::uint8_t unk10[0x90];  // 10
	};
	static_assert(sizeof(hclWorld) == 0xA0);

	/**
	 * A hclWorld of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBSWorld :
		public hclWorld  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBSWorld };
		static constexpr auto VTABLE{ VTABLE::hclBSWorld };

		// members
		std::uint8_t unkA0[0x8];  // A0
	};
	static_assert(sizeof(hclBSWorld) == 0xA8);
}
