#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"

namespace RE
{
	/**
	 * Havok's bounding-volume tree of things that don't move, by the packing of a node's box. domain is the box of the whole.
	 */
	namespace hkcdStaticTree
	{
		struct Codec3Axis
		{
		public:
			// members
			std::uint8_t xyz[3];  // 0
		};
		static_assert(sizeof(Codec3Axis) == 0x3);

		struct Codec3Axis4 :
			public Codec3Axis  // 0
		{
		public:
			// members
			std::uint8_t data;  // 3
		};
		static_assert(sizeof(Codec3Axis4) == 0x4);

		struct Codec3Axis5 :
			public Codec3Axis  // 0
		{
		public:
			// members
			std::uint8_t hiData;  // 3
			std::uint8_t loData;  // 4
		};
		static_assert(sizeof(Codec3Axis5) == 0x5);

		struct Codec3Axis6 :
			public Codec3Axis  // 0
		{
		public:
			// members
			std::uint8_t  hiData;  // 3
			std::uint16_t loData;  // 4
		};
		static_assert(sizeof(Codec3Axis6) == 0x6);

		struct CodecRaw
		{
		public:
			// members
			hkAabb aabb;  // 00
		};
		static_assert(sizeof(CodecRaw) == 0x20);

		template <class Codec>
		struct DynamicStorage
		{
		public:
			// members
			hkArray<Codec> nodes;  // 00
		};
		using DynamicStorage4 = DynamicStorage<Codec3Axis4>;
		using DynamicStorage5 = DynamicStorage<Codec3Axis5>;
		using DynamicStorage6 = DynamicStorage<Codec3Axis6>;
		using DynamicStorage32 = DynamicStorage<CodecRaw>;

		template <class Storage>
		struct Tree :
			public Storage  // 00
		{
		public:
			// members
			hkAabb domain;  // 10
		};
		using DefaultTreeStorage4 = Tree<DynamicStorage4>;
		using DefaultTreeStorage5 = Tree<DynamicStorage5>;
		using DefaultTreeStorage6 = Tree<DynamicStorage6>;
		using DefaultTreeStorage32 = Tree<DynamicStorage32>;
		static_assert(sizeof(DefaultTreeStorage4) == 0x30);
		static_assert(sizeof(DefaultTreeStorage5) == 0x30);
		static_assert(sizeof(DefaultTreeStorage6) == 0x30);
		static_assert(sizeof(DefaultTreeStorage32) == 0x30);
	}
}
