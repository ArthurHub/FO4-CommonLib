#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"

namespace RE
{
	/**
	 * Havok's bounding-volume tree whose leaves can move. The four stored forms differ in the node's codec only.
	 */
	namespace hkcdDynamicTree
	{
		/**
		 * A node whose reflected bytes are only its box.
		 */
		struct Codec32
		{
		public:
			// members
			hkAabb aabb;  // 00
		};
		static_assert(sizeof(Codec32) == 0x20);

		struct CodecInt16
		{
		public:
			struct IntAabb :
				public hkAabb16  // 00
			{};
			static_assert(sizeof(IntAabb) == 0x10);

			// members
			IntAabb       aabb;         // 00
			std::uint32_t parent;       // 10
			std::uint32_t children[2];  // 14
			std::uint32_t pad;          // 1C
		};
		static_assert(sizeof(CodecInt16) == 0x20);

		template <class Index>
		struct CodecRaw
		{
		public:
			// members
			hkAabb aabb;         // 00
			Index  parent;       // 20
			Index  children[2];  // 24 or 28
		};
		using CodecRawUint = CodecRaw<std::uint32_t>;
		using CodecRawUlong = CodecRaw<std::uint64_t>;
		static_assert(sizeof(CodecRawUint) == 0x30);
		static_assert(sizeof(CodecRawUlong) == 0x40);

		template <class Codec, class Index>
		struct DynamicStorage
		{
		public:
			// members
			hkArray<Codec> nodes;      // 00
			Index          firstFree;  // 10
		};
		using DynamicStorage16 = DynamicStorage<Codec32, std::uint16_t>;
		using DynamicStorage32 = DynamicStorage<CodecRawUint, std::uint32_t>;
		using DynamicStorageInt16 = DynamicStorage<CodecInt16, std::uint32_t>;
		using DynamicStoragePtr = DynamicStorage<CodecRawUlong, std::uint64_t>;

		template <class Storage, class Index>
		struct Tree :
			public Storage  // 00
		{
		public:
			// members
			std::uint32_t numLeaves;  // 18
			std::uint32_t path;       // 1C
			Index         root;       // 20
		};
		using DefaultTree32Storage = Tree<DynamicStorage16, std::uint16_t>;
		using DefaultTree48Storage = Tree<DynamicStorage32, std::uint32_t>;
		using DefaultTreeInt16Storage = Tree<DynamicStorageInt16, std::uint32_t>;
		using DefaultTreePtrStorage = Tree<DynamicStoragePtr, std::uint64_t>;
		static_assert(sizeof(DefaultTree32Storage) == 0x28);
		static_assert(sizeof(DefaultTree48Storage) == 0x28);
		static_assert(sizeof(DefaultTreeInt16Storage) == 0x28);
		static_assert(sizeof(DefaultTreePtrStorage) == 0x28);
	}
}
