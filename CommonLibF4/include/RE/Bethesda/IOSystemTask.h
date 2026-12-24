#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IOSystemTask :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IOSystemTask };
		static constexpr auto VTABLE{ VTABLE::IOSystemTask };

		// add
		virtual ~IOSystemTask();  // 00
		virtual void Run();       // 01 - PDB: BGSCombinedCellGeometryDB::PreloadTask::Run(void)

		// members
		std::uint8_t unk0C[0x14];  // 0C
	};
	static_assert(sizeof(IOSystemTask) == 0x20);

	namespace BGSCombinedCellGeometryDB
	{
		/**
		 * A IOSystemTask of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) PreloadTask :
			public IOSystemTask  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__PreloadTask };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__PreloadTask };

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			std::uint8_t unk20[0xE360];  // VR 20
#else
			std::uint8_t unk20[0xE560];  // 20
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(PreloadTask) == 0xE380);
#else
		static_assert(sizeof(PreloadTask) == 0xE580);
#endif
	}
}
