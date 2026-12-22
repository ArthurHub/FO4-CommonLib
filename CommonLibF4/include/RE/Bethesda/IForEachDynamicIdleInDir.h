#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IForEachDynamicIdleInDir
	{
	public:
		static constexpr auto RTTI{ RTTI::IForEachDynamicIdleInDir };
		static constexpr auto VTABLE{ VTABLE::IForEachDynamicIdleInDir };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(IForEachDynamicIdleInDir) == 0x8);
}
