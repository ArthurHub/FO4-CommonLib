#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) bhkIAddToWorld
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkIAddToWorld };
		static constexpr auto VTABLE{ VTABLE::bhkIAddToWorld };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(bhkIAddToWorld) == 0x8);
}
