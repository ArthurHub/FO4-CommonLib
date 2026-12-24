#pragma once

#include "RE/Bethesda/BSTSingleton.h"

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

	/**
	 * An IMovementControllerDataTracker that tracks nothing: a static singleton. It adds no fields.
	 */
	class __declspec(novtable) MovementControllerNullDataTracker :
		public IMovementControllerDataTracker,                          // 00
		public BSTSingletonImplicit<MovementControllerNullDataTracker>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementControllerNullDataTracker };
		static constexpr auto VTABLE{ VTABLE::MovementControllerNullDataTracker };
	};
	static_assert(sizeof(MovementControllerNullDataTracker) == 0x8);
}
