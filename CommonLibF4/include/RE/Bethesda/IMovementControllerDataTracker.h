#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IMovementControllerDataTracker
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementControllerDataTracker };
		static constexpr auto VTABLE{ VTABLE::IMovementControllerDataTracker };

		// add
		virtual ~IMovementControllerDataTracker();  // 00
		virtual void Unk_01();                      // 01
	};
	static_assert(sizeof(IMovementControllerDataTracker) == 0x8);
}
