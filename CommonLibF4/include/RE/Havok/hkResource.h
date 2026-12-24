#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkResource :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResource };
		static constexpr auto VTABLE{ VTABLE::hkResource };

		// add
		virtual void Unk_04();              // 04
		virtual void CallDestructors();     // 05 - PDB: LOCALNAMESPACE::hkNativeResource::callDestructors(void)
		virtual void GetImportsExports();   // 06 - PDB: hkPackfileData::getImportsExports(hkArray<hkResource::Import,hkContainerHeapAllocator>&,hkArray<hkResource::Export,hkContainerHeapAllocator>&)
		virtual void GetContentsPointer();  // 07 - PDB: LOCALNAMESPACE::hkNativeResource::getContentsPointer(char*,hkTypeInfoRegistry*)
		virtual void Unk_08();              // 08
	};
	static_assert(sizeof(hkResource) == 0x10);

	/**
	 * A hkResource of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkObjectResource :
		public hkResource  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkObjectResource };
		static constexpr auto VTABLE{ VTABLE::hkObjectResource };

		// add
		virtual void StealContentsPointer();  // 09 - PDB: hkObjectResource::stealContentsPointer(char*,hkTypeInfoRegistry*)

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkObjectResource) == 0x30);

	/**
	 * A hkResource of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkPackfileData :
		public hkResource  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkPackfileData };
		static constexpr auto VTABLE{ VTABLE::hkPackfileData };

		// members
		std::uint8_t unk10[0x98];  // 10
	};
	static_assert(sizeof(hkPackfileData) == 0xA8);

	namespace LOCALNAMESPACE
	{
		/**
		 * A hkResource of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) hkNativeResource :
			public hkResource  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LOCALNAMESPACE__hkNativeResource };
			static constexpr auto VTABLE{ VTABLE::LOCALNAMESPACE__hkNativeResource };

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(hkNativeResource) == 0x30);
	}
}
