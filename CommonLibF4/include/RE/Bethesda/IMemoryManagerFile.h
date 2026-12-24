#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IMemoryManagerFile
	{
	public:
		static constexpr auto RTTI{ RTTI::IMemoryManagerFile };
		static constexpr auto VTABLE{ VTABLE::IMemoryManagerFile };

		// add
		virtual void Unk_00();  // 00
		virtual void Read();    // 01 - PDB: MemoryManagerFile::Read(void*,unsigned___int64)
		virtual void Write();   // 02 - PDB: MemoryManagerFile::Write(void*,unsigned___int64)
		virtual void Size();    // 03 - PDB: MemoryManagerFile::Size(void)
		virtual void Seek();    // 04 - PDB: MemoryManagerFile::Seek(int)
	};
	static_assert(sizeof(IMemoryManagerFile) == 0x8);

	/**
	 * A IMemoryManagerFile of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MemoryManagerFile :
		public IMemoryManagerFile  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MemoryManagerFile };
		static constexpr auto VTABLE{ VTABLE::MemoryManagerFile };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(MemoryManagerFile) == 0x18);

	/**
	 * A singleton interface: by its name, the factory of IMemoryManagerFile. Its functions are not mapped.
	 */
	class __declspec(novtable) IMemoryManagerFileFactory :
		public BSTSingletonExplicit<IMemoryManagerFileFactory>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IMemoryManagerFileFactory };
		static constexpr auto VTABLE{ VTABLE::IMemoryManagerFileFactory };

		virtual ~IMemoryManagerFileFactory();  // 00

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IMemoryManagerFileFactory) == 0x8);
}
