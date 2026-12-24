#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) IMovementControllerNPCFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementControllerNPCFunctor };
		static constexpr auto VTABLE{ VTABLE::IMovementControllerNPCFunctor };

		// add
		virtual void                       Unk_00();                                         // 00
		virtual BSContainer::ForEachResult operator()(MovementControllerNPC& a_controller);  // 01
	};
	static_assert(sizeof(IMovementControllerNPCFunctor) == 0x8);
}
