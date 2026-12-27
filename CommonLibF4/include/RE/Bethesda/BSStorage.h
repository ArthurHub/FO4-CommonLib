#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/MemoryManager.h"
namespace RE
{
	namespace BSScript
	{
		class IVirtualMachine;
	}

	class BGSSaveLoadFile;

	namespace BSStorageDefs
	{
		enum class ErrorCode;
		enum class SeekMode;
		struct StreamBuffer
		{
			// TODO: add funcs
			std::size_t                    size;
			MemoryManager::AutoScrapBuffer buffer;
			void*                          ptrCur;
		};
	}

	class __declspec(novtable) BSStorage :
		public BSIntrusiveRefCounted
	{
	public:
		inline static constexpr auto RTTI = { RTTI::BSStorage };
		inline static constexpr auto VTABLE = { VTABLE::BSStorage };

		virtual ~BSStorage();  // 00

		// TODO: Read and Write are templates
		virtual std::size_t              GetSize() const = 0;                                                       // 01
		virtual std::size_t              GetPosition() const = 0;                                                   // 02
		virtual BSStorageDefs::ErrorCode Seek(std::size_t a_offset, BSStorageDefs::SeekMode a_seekMode) const = 0;  // 03
		virtual BSStorageDefs::ErrorCode Read(std::size_t a_numBytes, std::byte* a_bytes) const = 0;                // 04
		virtual BSStorageDefs::ErrorCode Write(std::size_t a_numBytes, const std::byte* a_bytes) = 0;               // 05

		// members
		bool                         unk0C;              // 0C
		bool                         unk0D;              // 0D
		uint16_t                     unk0E;              // 0E
		BSStorageDefs::StreamBuffer* buf;                // 10
		bool                         usingStreambuffer;  //18
	};
	static_assert(sizeof(BSStorage) == 0x20);

	namespace BSScript
	{
		/**
		 * A BSStorage of the engine's. It adds no fields to BSStorage.
		 */
		class __declspec(novtable) IStore :
			public BSStorage  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__IStore };
			static constexpr auto VTABLE{ VTABLE::BSScript__IStore };

			// add
			virtual bool Open(const char* a_name);  // 06
			virtual void Close();                   // 07 - PDB: GameScript::Store::Close(void)
			virtual void Unk_08();                  // 08
			virtual void Unk_09();                  // 09
			virtual void Unk_0A();                  // 0A
			virtual bool GetIsEOS();                // 0B
		};
		static_assert(sizeof(IStore) == 0x20);
	}

	namespace GameScript
	{
		/**
		 * A BSScript::IStore of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Store :
			public BSScript::IStore  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Store };
			static constexpr auto VTABLE{ VTABLE::GameScript__Store };

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(Store) == 0x40);
	}

	/**
	 * Keeps only the position: what is written to it is counted, not kept.
	 */
	class __declspec(novtable) BSCounterStorage :
		public BSStorage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCounterStorage };
		static constexpr auto VTABLE{ VTABLE::BSCounterStorage };

		// members
		std::uint64_t bufferSize;       // 20
		std::uint64_t currentPosition;  // 28
	};
	static_assert(sizeof(BSCounterStorage) == 0x30);

	/**
	 * A BSStorage of the engine's.
	 */
	class __declspec(novtable) LoadStorageWrapper :
		public BSStorage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadStorageWrapper };
		static constexpr auto VTABLE{ VTABLE::LoadStorageWrapper };

		// members
		BGSSaveLoadFile* file;           // 20
		std::uint32_t    startPosition;  // 28 - where in the file the storage begins
	};
	static_assert(sizeof(LoadStorageWrapper) == 0x30);

	/**
	 * A BSStorage of the engine's.
	 */
	class __declspec(novtable) SaveStorageWrapper :
		public BSStorage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SaveStorageWrapper };
		static constexpr auto VTABLE{ VTABLE::SaveStorageWrapper };

		// members
		BGSSaveLoadFile* file;           // 20
		std::uint32_t    startPosition;  // 28 - where in the file the storage begins
	};
	static_assert(sizeof(SaveStorageWrapper) == 0x30);

	namespace GameScript
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) TeleportEventHandler :
			public BSTSingletonSDM<GameScript::TeleportEventHandler>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__TeleportEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__TeleportEventHandler };

			// add
			virtual void Unk_00();  // 00

			// members
			BSScript::IVirtualMachine* vm;              // 10
			std::uint64_t              broadcaster[4];  // 18 - a lock and the BSTArray of the script objects that want the event
		};
		static_assert(sizeof(TeleportEventHandler) == 0x38);
	}
}
