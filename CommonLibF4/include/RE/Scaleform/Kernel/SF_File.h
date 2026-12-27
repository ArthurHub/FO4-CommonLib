#pragma once

#include "RE/Scaleform/Kernel/SF_RefCount.h"

namespace RE
{
	namespace Scaleform
	{
		/**
		 * A class of the engine's. It has no fields.
		 */
		class FileConstants
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__FileConstants };
		};
		static_assert(std::is_empty_v<FileConstants>);

		/**
		 * A RefCountBase of the engine's. It adds no fields.
		 */
		class __declspec(novtable) File :
			public Scaleform::RefCountBase<Scaleform::File, 2>,  // 00
			public Scaleform::FileConstants                      // 10
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__File };
			static constexpr auto VTABLE{ VTABLE::Scaleform__File };

			// override (Scaleform::RefCountBase<Scaleform::File, 2>)
			~File() override;  // 00

			// add
			virtual void Unk_01() = 0;  // 01
			virtual void Unk_02() = 0;  // 02
			virtual void Unk_03() = 0;  // 03
			virtual void Unk_04() = 0;  // 04
			virtual void Unk_05() = 0;  // 05
			virtual void Unk_06() = 0;  // 06
			virtual void Unk_07() = 0;  // 07
			virtual void Unk_08() = 0;  // 08
			virtual void Unk_09() = 0;  // 09
			virtual void Unk_0A() = 0;  // 0A
			virtual void Unk_0B() = 0;  // 0B
			virtual void Unk_0C() = 0;  // 0C
			virtual void Unk_0D() = 0;  // 0D
			virtual void Unk_0E() = 0;  // 0E
			virtual void Unk_0F() = 0;  // 0F
			virtual void Unk_10();      // 10
			virtual void Unk_11() = 0;  // 11
			virtual void Unk_12() = 0;  // 12
			virtual void Unk_13() = 0;  // 13
		};
		static_assert(sizeof(File) == 0x10);

		/**
		 * A File of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) MemoryFile :
			public Scaleform::File  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Scaleform__MemoryFile };
			static constexpr auto VTABLE{ VTABLE::Scaleform__MemoryFile };

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(MemoryFile) == 0x30);
	}

	namespace ScaleformFile
	{
		/**
		 * A MemoryFile of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) MemoryFile :
			public Scaleform::MemoryFile  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ScaleformFile__MemoryFile };
			static constexpr auto VTABLE{ VTABLE::ScaleformFile__MemoryFile };

			// members
			std::uint8_t unk30[0x8];  // 30
		};
		static_assert(sizeof(MemoryFile) == 0x38);
	}
}
