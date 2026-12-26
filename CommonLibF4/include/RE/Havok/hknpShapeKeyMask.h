#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseObject.h"

namespace RE
{
	class hknpCompoundShape;
	class hknpCompressedMeshShape;
	struct hknpShapeKeyMask;

	/**
	 * Turns a composite shape's children on and off by shape key. hknpShape::CreateShapeKeyMask makes the shape's own
	 * kind; a change counts once CommitChanges ran.
	 */
	struct __declspec(novtable) hknpShapeKeyMask :
		public hkBaseObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpShapeKeyMask };
		static constexpr auto VTABLE{ VTABLE::hknpShapeKeyMask };

		// add
		virtual void         SetShapeKeyEnabled(std::uint32_t a_key, bool a_enabled) = 0;  // 02
		virtual void         CommitChanges() = 0;                                          // 03
		virtual bool         IsShapeKeyEnabled(std::uint32_t a_key) const = 0;             // 04
		virtual std::int32_t CalcSize() const = 0;                                         // 05 - the mask's size in bytes
	};
	static_assert(sizeof(hknpShapeKeyMask) == 0x8);

	/**
	 * A hknpShapeKeyMask of the engine's. It adds no fields to hknpShapeKeyMask.
	 */
	struct __declspec(novtable) hknpCompoundShapeKeyMask :
		public hknpShapeKeyMask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompoundShapeKeyMask };
		static constexpr auto VTABLE{ VTABLE::hknpCompoundShapeKeyMask };

		// add
		virtual bool IsInstanceEnabled(std::int16_t a_instance) const = 0;  // 06 - the bit of a convex part; a part with parts of its own has a mask
	};
	static_assert(sizeof(hknpCompoundShapeKeyMask) == 0x8);

	/**
	 * A hknpCompoundShapeKeyMask of the engine's.
	 */
	struct __declspec(novtable) hknpCompoundShapeInternalsKeyMask :
		public hknpCompoundShapeKeyMask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompoundShapeInternalsKeyMask };
		static constexpr auto VTABLE{ VTABLE::hknpCompoundShapeInternalsKeyMask };

		// members
		hknpCompoundShape*         shape;          // 08
		hkArray<hknpShapeKeyMask*> instanceMasks;  // 10
		hkArray<std::uint32_t>     filter;         // 20
	};
	static_assert(sizeof(hknpCompoundShapeInternalsKeyMask) == 0x30);

	/**
	 * A hknpCompoundShapeInternalsKeyMask of the engine's. It adds no fields to hknpCompoundShapeInternalsKeyMask.
	 */
	struct __declspec(novtable) hknpStaticCompoundShapeKeyMask :
		public hknpCompoundShapeInternalsKeyMask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpStaticCompoundShapeKeyMask };
		static constexpr auto VTABLE{ VTABLE::hknpStaticCompoundShapeKeyMask };
	};
	static_assert(sizeof(hknpStaticCompoundShapeKeyMask) == 0x30);

	namespace hknpCompressedMeshShapeInternals
	{
		/**
		 * A hknpShapeKeyMask of the engine's: a compressed mesh shape's.
		 */
		struct __declspec(novtable) KeyMask :
			public hknpShapeKeyMask  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hknpCompressedMeshShapeInternals__KeyMask };
			static constexpr auto VTABLE{ VTABLE::hknpCompressedMeshShapeInternals__KeyMask };

			// members
			const hknpCompressedMeshShape* shape;   // 08 - not counted
			hkArray<std::uint32_t>         filter;  // 10
		};
		static_assert(sizeof(KeyMask) == 0x20);
	}
}
