#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSResource/Stream.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSThread.h"

namespace RE::BSResource
{
	class LooseFileLocation;

	class AsyncStream;
	class LocationTraverser;
	class Stream;

	class __declspec(novtable) Location
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__Location };
		static constexpr auto VTABLE{ VTABLE::BSResource__Location };

		virtual ~Location() {}  // 00

		// add
		virtual ErrorCode DoMount() { return ErrorCode::kNone; }                                                                                                              // 01
		virtual void      DoUnmount() { return; }                                                                                                                             // 02
		virtual ErrorCode DoCreateStream(const char* a_path, BSTSmartPointer<Stream>& a_result, Location*& a_location, bool a_writable, LocationTraverser* a_traverser) = 0;  // 03
		virtual ErrorCode DoCreateAsyncStream(
			[[maybe_unused]] const char*                   a_path,
			[[maybe_unused]] BSTSmartPointer<AsyncStream>& a_result,
			[[maybe_unused]] Location*&                    a_location,
			[[maybe_unused]] bool                          a_writable,
			[[maybe_unused]] LocationTraverser*            a_traverser) { return ErrorCode::kUnsupported; }       // 04
		virtual ErrorCode DoTraversePrefix(char const* a_prefix, LocationTraverser& a_traverser) = 0;  // 05
		virtual ErrorCode DoGetInfo(
			[[maybe_unused]] char const*        a_path,
			[[maybe_unused]] Info&              a_result,
			[[maybe_unused]] LocationTraverser* a_traverser) { return ErrorCode::kUnsupported; }  // 07
		virtual ErrorCode DoGetInfo(
			[[maybe_unused]] char const* a_path,
			[[maybe_unused]] Info&       a_result,
			[[maybe_unused]] Location*&  a_location) { return ErrorCode::kUnsupported; }  // 06
		virtual ErrorCode DoDelete(
			[[maybe_unused]] char const* a_path) { return ErrorCode::kUnsupported; }                 // 08
		[[nodiscard]] virtual char const*   DoGetName() const { return nullptr; }                    // 09
		[[nodiscard]] virtual std::uint32_t DoQBufferHint() const { return 0x10000; }                // 0A
		[[nodiscard]] virtual std::uint32_t DoGetMinimumAsyncPacketSize() const { return 0x10000; }  // 0B

		F4_HEAP_REDEFINE_NEW(Location);

		// members
		bool mounted;  // 08
	};
	static_assert(sizeof(Location) == 0x10);

	/**
	 * A BSResource::Location of the engine's.
	 */
	class __declspec(novtable) CacheDrive :
		public BSResource::Location  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__CacheDrive };
		static constexpr auto VTABLE{ VTABLE::BSResource__CacheDrive };
		class Op;

		class Impl;
		class Task;

		// members
		void*              impl;                    // 10
		std::uint32_t      minimumAsyncPacketSize;  // 18
		LooseFileLocation* partitions;              // 20
		std::uint32_t      numPartitions;           // 28
		bool               asyncSupported;          // 2C
		bool               available;               // 2D
	};
	static_assert(sizeof(CacheDrive) == 0x30);

	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CacheDrive::Task :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__CacheDrive__Task };
		static constexpr auto VTABLE{ VTABLE::BSResource__CacheDrive__Task };

		// add
		virtual ~Task();                // 00
		virtual void OnBeginInitial();  // 01 - BSResource::CacheDrive::Task::OnBeginInitial - PDB: BSResource::CacheDrive::Task::OnBeginInitial(unsigned int,unsigned int *)
		virtual void Unk_02();          // 02
		virtual void Unk_03();          // 03
		virtual void Unk_04();          // 04
		virtual void Unk_05();          // 05
		virtual void Unk_06();          // 06
		virtual void Unk_07();          // 07

		// members
		std::uint8_t unk0C[0x34];  // 0C
	};
	static_assert(sizeof(CacheDrive::Task) == 0x40);

	/**
	 * A BSThread of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CacheDrive::Impl :
		public BSThread,              // 00
		public BSIntrusiveRefCounted  // 50
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__CacheDrive__Impl };
		static constexpr auto VTABLE{ VTABLE::BSResource__CacheDrive__Impl };

		// members
		std::uint8_t unk54[0x44];  // 54
	};
	static_assert(sizeof(CacheDrive::Impl) == 0x98);

	/**
	 * The files below a directory of the disk.
	 */
	class __declspec(novtable) LooseFileLocation :
		public BSResource::Location  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__LooseFileLocation };
		static constexpr auto VTABLE{ VTABLE::BSResource__LooseFileLocation };

		/**
		 * The constructor, for the files below a directory. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] LooseFileLocation* ctor(const char* a_directory)
		{
			using func_t = decltype(&LooseFileLocation::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(697499, 0, 0x19CE60) };  // VR: checked
			return func(this, a_directory);
		}

		// members
		BSFixedString directory;               // 10
		std::uint32_t minimumAsyncPacketSize;  // 18 - DoGetMinimumAsyncPacketSize's answer, 0x10000 when made
		bool          asyncStreams;            // 1C - DoCreateAsyncStream makes none without it; false when made. The name is ours
	};
	static_assert(sizeof(LooseFileLocation) == 0x20);

	/**
	 * A BSResource::ICacheDriveOp of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CacheDrive::Op :
		public BSResource::ICacheDriveOp  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__CacheDrive__Op };
		static constexpr auto VTABLE{ VTABLE::BSResource__CacheDrive__Op };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(CacheDrive::Op) == 0x48);
}
