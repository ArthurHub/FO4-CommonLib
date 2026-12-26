#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	template <class T>
	class hkBitFieldStorage
	{
	public:
		// members
		T            words;    // 00
		std::int32_t numBits;  // 10
	};

	template <class T>
	class hkBitFieldBase
	{
	public:
		// members
		T storage;  // 00
	};

	class hkBitField :
		public hkBitFieldBase<hkBitFieldStorage<hkArray<std::uint32_t>>>  // 00
	{};
	static_assert(sizeof(hkBitField) == 0x18);

	template <class T>
	class hkOffsetBitFieldStorage
	{
	public:
		// members
		T            words;   // 00
		std::int32_t offset;  // 10
	};

	class hkOffsetBitField :
		public hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<std::uint32_t>>>  // 00
	{};
	static_assert(sizeof(hkOffsetBitField) == 0x18);
}
