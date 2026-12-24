#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) ITrianglePathSplitter
	{
	public:
		static constexpr auto RTTI{ RTTI::ITrianglePathSplitter };
		static constexpr auto VTABLE{ VTABLE::ITrianglePathSplitter };

		// add
		virtual ~ITrianglePathSplitter();  // 00
		virtual void Unk_01();             // 01
		virtual void Unk_02();             // 02
	};
	static_assert(sizeof(ITrianglePathSplitter) == 0x8);

	/**
	 * A ITrianglePathSplitter of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) TrianglePathWaterAndLedgeSplitter :
		public ITrianglePathSplitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TrianglePathWaterAndLedgeSplitter };
		static constexpr auto VTABLE{ VTABLE::TrianglePathWaterAndLedgeSplitter };

		// members
		std::uint8_t unk08[0x60];  // 08
	};
	static_assert(sizeof(TrianglePathWaterAndLedgeSplitter) == 0x68);
}
