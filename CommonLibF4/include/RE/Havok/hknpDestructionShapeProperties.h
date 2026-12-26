#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpDestructionShapeProperties :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDestructionShapeProperties };
		static constexpr auto VTABLE{ VTABLE::hknpDestructionShapeProperties };

		// members
		hkTransformf worldFromShape;          // 10
		hkBool       isHierarchicalCompound;  // 50
		hkBool       hasDestructionShapes;    // 51
	};
	static_assert(sizeof(hknpDestructionShapeProperties) == 0x60);
}
