#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSByteBuffer
	{
	public:
		static constexpr auto RTTI{ RTTI::BSByteBuffer };
		static constexpr auto VTABLE{ VTABLE::BSByteBuffer };

		// add
		virtual ~BSByteBuffer();  // 00

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(BSByteBuffer) == 0x30);
}
