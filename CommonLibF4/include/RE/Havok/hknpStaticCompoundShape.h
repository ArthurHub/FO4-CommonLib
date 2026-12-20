#pragma once

#include "RE/Havok/hknpCompoundShape.h"

namespace RE
{
	/**
	 * A compound whose children stay where they are.
	 */
	class __declspec(novtable) hknpStaticCompoundShape :
		public hknpCompoundShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpStaticCompoundShape };
		static constexpr auto VTABLE{ VTABLE::hknpStaticCompoundShape };

		/**
		 * Builds a compound in memory of the Havok heap of the calling thread. It has one reference, which RemoveReference
		 * gives back, and takes one on each child's shape. nullptr when the thread has no Havok heap.
		 */
		[[nodiscard]] static hknpStaticCompoundShape* Create(const hknpCompoundShapeCinfo& a_cinfo)
		{
			return detail::CreateCompoundShape<hknpStaticCompoundShape>(a_cinfo, REL::RelocationID(184740, 2280860));  // VR: checked
		}

		// members
		hkReferencedObject* boundingVolumeData;  // C0 - counted, a hknpStaticCompoundShapeData
	};
	static_assert(sizeof(hknpStaticCompoundShape) == 0xD0);
}
