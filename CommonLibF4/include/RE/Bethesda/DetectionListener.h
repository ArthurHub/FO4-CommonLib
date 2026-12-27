#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class ActorKnowledge;

	/**
	 * A NiRefObject of the engine's. It adds no fields to NiRefObject.
	 */
	class __declspec(novtable) DetectionListener :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DetectionListener };
		static constexpr auto VTABLE{ VTABLE::DetectionListener };

		// add
		virtual void DetectionUpdated();  // 02 - PDB: DetectionCollector::DetectionUpdated(ActorKnowledge*)
		virtual void Unk_03();            // 03
		virtual void Unk_04();            // 04
	};
	static_assert(sizeof(DetectionListener) == 0x10);

	/**
	 * A DetectionListener of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatGroupDetectionListener :
		public DetectionListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatGroupDetectionListener };
		static constexpr auto VTABLE{ VTABLE::CombatGroupDetectionListener };

		// add
		virtual void Unk_05();  // 05

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(CombatGroupDetectionListener) == 0x18);

	/**
	 * A DetectionListener of the engine's.
	 */
	class __declspec(novtable) DetectionCollector :
		public DetectionListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DetectionCollector };
		static constexpr auto VTABLE{ VTABLE::DetectionCollector };

		// add
		virtual void DetectionFinished();  // 05 - PDB: DisguiseEffect::DetectionChecker::DetectionFinished(void)

		// members
		BSTArray<ActorKnowledge*> knowledge;  // 10 - counted
		std::uint32_t             count;      // 28
		std::uint32_t             flags;      // 2C
	};
	static_assert(sizeof(DetectionCollector) == 0x30);
}
