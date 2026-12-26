#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkJobQueue;
	class hkTaskQueue;
	class hkTimerData;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkThreadPool :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkThreadPool };
		static constexpr auto VTABLE{ VTABLE::hkThreadPool };

		// add
		virtual void ProcessJobQueue();  // 04 - PDB: bhkThreadPool::processJobQueue(hkJobQueue*,hkJobType)
		virtual void Unk_05();           // 05
		virtual bool IsProcessing();     // 06
		virtual void Unk_07();           // 07
		virtual void Unk_08();           // 08
		virtual void Unk_09();           // 09
		virtual void Unk_0A();           // 0A
		virtual void Unk_0B();           // 0B
		virtual void Unk_0C();           // 0C
	};
	static_assert(sizeof(hkThreadPool) == 0x10);

	/**
	 * A hkThreadPool of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkThreadPool :
		public hkThreadPool  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkThreadPool };
		static constexpr auto VTABLE{ VTABLE::bhkThreadPool };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(bhkThreadPool) == 0x38);
}
