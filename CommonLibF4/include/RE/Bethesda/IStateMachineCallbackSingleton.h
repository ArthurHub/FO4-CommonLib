#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IStateMachineCallbackSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IStateMachineCallbackSingleton };
		static constexpr auto VTABLE{ VTABLE::IStateMachineCallbackSingleton };

		// add
		virtual ~IStateMachineCallbackSingleton();  // 00
		virtual void Unk_01();                      // 01
		virtual void Unk_02();                      // 02
	};
	static_assert(sizeof(IStateMachineCallbackSingleton) == 0x8);
}
