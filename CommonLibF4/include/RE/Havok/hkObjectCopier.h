#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkRelocationInfo;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkObjectCopier :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkObjectCopier };
		static constexpr auto VTABLE{ VTABLE::hkObjectCopier };

		/**
		 * How a platform lays out a class.
		 */
		struct StructureLayout
		{
		public:
			// members
			std::uint8_t bytesInPointer;  // 0
			std::uint8_t littleEndian;    // 1
			std::uint8_t reusePadding;    // 2 - a derived class's members may start in its base's tail padding
			std::uint8_t emptyBaseClass;  // 3 - an empty base takes no room
		};
		static_assert(sizeof(StructureLayout) == 0x4);

		// add
		virtual hkResult       CopyObject(const void* a_dataIn, const hkClass& a_classIn, hkStreamWriter* a_dataOut, const hkClass& a_classOut, hkRelocationInfo& a_reloc);  // 04
		virtual hkBool32       AreMembersCompatible(const hkClassMember& a_src, const hkClassMember& a_dst);                                                                 // 05
		virtual const hkClass* LookupClass(const hkClass& a_class);                                                                                                          // 06

		// members
		StructureLayout layoutIn;   // 10
		StructureLayout layoutOut;  // 14
		std::uint32_t   flags;      // 18 - 1: a member that isn't serialized gets its default, 2: such a member is left out
		hkBool          byteSwap;   // 1C
		std::uint8_t    pad1D[3];   // 1D
	};
	static_assert(sizeof(hkObjectCopier) == 0x20);
}
