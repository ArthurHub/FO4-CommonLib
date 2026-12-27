#pragma once

namespace RE
{
	namespace hkcdGskBase
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) ShapeInterface
		{
		public:
			static constexpr auto RTTI{ RTTI::hkcdGskBase__ShapeInterface };
			static constexpr auto VTABLE{ VTABLE::hkcdGskBase__ShapeInterface };

			// add
			virtual void Unk_00();                       // 00
			virtual void getSupportingVertices() const;  // 01 - PDB: hkcdGsk_Vector4ShapeInterface::getSupportingVertices(void const *,hkVector4f const &,void const *,hkTransformf const &,hkcdVertex *,hkcdVertex *,hkVector4f *)const
		};
		static_assert(sizeof(ShapeInterface) == 0x8);
	}

	/**
	 * A ShapeInterface of the engine's. It adds no fields.
	 */
	class __declspec(novtable) hkcdGsk_Vector4ShapeInterface :
		public hkcdGskBase::ShapeInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdGsk_Vector4ShapeInterface };
		static constexpr auto VTABLE{ VTABLE::hkcdGsk_Vector4ShapeInterface };

		// override (hkcdGskBase::ShapeInterface)
		void Unk_00() override;                       // 00
		void getSupportingVertices() const override;  // 01 - PDB: hkcdGsk_Vector4ShapeInterface::getSupportingVertices(void const *,hkVector4f const &,void const *,hkTransformf const &,hkcdVertex *,hkcdVertex *,hkVector4f *)const
	};
	static_assert(sizeof(hkcdGsk_Vector4ShapeInterface) == 0x8);

	/**
	 * A ShapeInterface of the engine's. It adds no fields.
	 */
	class __declspec(novtable) hknpConvexConvexShapeBaseInterface :
		public hkcdGskBase::ShapeInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConvexConvexShapeBaseInterface };
		static constexpr auto VTABLE{ VTABLE::hknpConvexConvexShapeBaseInterface };

		// override (hkcdGskBase::ShapeInterface)
		void Unk_00() override;                       // 00
		void getSupportingVertices() const override;  // 01 - PDB: hknpConvexConvexShapeBaseInterface::getSupportingVertices(void const *,hkVector4f const &,void const *,hkTransformf const &,hkcdVertex *,hkcdVertex *,hkVector4f *)const
	};
	static_assert(sizeof(hknpConvexConvexShapeBaseInterface) == 0x8);
}
