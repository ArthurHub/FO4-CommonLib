#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	struct hkGeometry;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpExternMeshShapeGeometry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpExternMeshShapeGeometry };
		static constexpr auto VTABLE{ VTABLE::hknpExternMeshShapeGeometry };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
	};
	static_assert(sizeof(hknpExternMeshShapeGeometry) == 0x10);

	/**
	 * A hknpExternMeshShapeGeometry of the engine's.
	 */
	class __declspec(novtable) hknpDefaultExternMeshShapeGeometry :
		public hknpExternMeshShapeGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDefaultExternMeshShapeGeometry };
		static constexpr auto VTABLE{ VTABLE::hknpDefaultExternMeshShapeGeometry };

		// members
		alignas(0x10) hkRefPtr<hkGeometry> geometry;  // 10
	};
	static_assert(sizeof(hknpDefaultExternMeshShapeGeometry) == 0x20);
}
