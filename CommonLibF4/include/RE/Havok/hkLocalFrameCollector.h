#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkLocalFrameCollector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLocalFrameCollector };
		static constexpr auto VTABLE{ VTABLE::hkLocalFrameCollector };

		// add
		virtual void AddFrame(const hkLocalFrame* a_frame, float a_distance);  // 04
	};
	static_assert(sizeof(hkLocalFrameCollector) == 0x10);

	/**
	 * A hkLocalFrameCollector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbClosestLocalFrameCollector :
		public hkLocalFrameCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbClosestLocalFrameCollector };
		static constexpr auto VTABLE{ VTABLE::hkbClosestLocalFrameCollector };

		// members
		std::uint8_t unk10[0x80];  // 10
	};
	static_assert(sizeof(hkbClosestLocalFrameCollector) == 0x90);
}
