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
}
