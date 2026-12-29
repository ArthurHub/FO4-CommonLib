#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/TESFile.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * The header of an archive of the old format (BSA), as the file has it. Its fields are not mapped.
	 */
	class BSArchiveHeader
	{
	public:
		static constexpr auto RTTI{ RTTI::BSArchiveHeader };

		// members
		std::uint8_t unk00[0x24];  // 00
	};
	static_assert(sizeof(BSArchiveHeader) == 0x24);

	/**
	 * An archive of the old format (BSA): its header and its folders. Its fields are not mapped.
	 */
	class BSArchive :
		public BSArchiveHeader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSArchive };

		// members
		std::uint8_t unk24[0xC];  // 24
	};
	static_assert(sizeof(BSArchive) == 0x30);

	/**
	 * An archive of the old format (BSA) as an open file. Its fields are not mapped.
	 */
	class __declspec(novtable) Archive :
		public BSFile,       // 00
		public NiRefObject,  // 1B0
		public BSArchive     // 1C0
	{
	public:
		static constexpr auto RTTI{ RTTI::Archive };
		static constexpr auto VTABLE{ VTABLE::Archive };

		// override (BSFile)
		~Archive() override;  // 00

		// members
		std::uint8_t      unk1F0[0x20];  // 1F0
		BSCriticalSection unk210;        // 210
		std::uint8_t      unk238[0x28];  // 238
	};
	static_assert(sizeof(Archive) == 0x260);
}
