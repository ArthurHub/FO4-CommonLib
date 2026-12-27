#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	struct hkbStateChooser;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbCustomIdSelector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomIdSelector };
		static constexpr auto VTABLE{ VTABLE::hkbCustomIdSelector };

		// add
		virtual bool canSelect();  // 04 - PDB: hkbTestIdSelector::canSelect(hkbNodeType)
		virtual void Unk_05();     // 05
	};
	static_assert(sizeof(hkbCustomIdSelector) == 0x10);

	/**
	 * A hkbCustomIdSelector of the engine's.
	 */
	class __declspec(novtable) hkbStateChooserWrapper :
		public hkbCustomIdSelector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateChooserWrapper };
		static constexpr auto VTABLE{ VTABLE::hkbStateChooserWrapper };

		// members
		hkRefPtr<hkbStateChooser> wrappedChooser;  // 10
	};
	static_assert(sizeof(hkbStateChooserWrapper) == 0x18);

	/**
	 * A hkbCustomIdSelector of the engine's.
	 */
	class __declspec(novtable) hkbTestIdSelector :
		public hkbCustomIdSelector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTestIdSelector };
		static constexpr auto VTABLE{ VTABLE::hkbTestIdSelector };

		// members
		std::int32_t int_;    // 10
		float        real;    // 14
		hkStringPtr  string;  // 18
	};
	static_assert(sizeof(hkbTestIdSelector) == 0x20);
}
