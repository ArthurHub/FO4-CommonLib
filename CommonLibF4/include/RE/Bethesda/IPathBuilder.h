#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPathBuilder
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathBuilder };
		static constexpr auto VTABLE{ VTABLE::IPathBuilder };

		// add
		virtual ~IPathBuilder();  // 00
		virtual void Unk_01();    // 01
		virtual void Unk_02();    // 02
	};
	static_assert(sizeof(IPathBuilder) == 0x8);
}
