#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hknpWeldingModifier
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpWeldingModifier };
		static constexpr auto VTABLE{ VTABLE::hknpWeldingModifier };

		// add
		virtual void Unk_00();                   // 00
		virtual void PostMeshCollideCallback();  // 01 - PDB: hknpMotionWeldingModifier::postMeshCollideCallback(hknpSimulationThreadContext&,hknpModifierSharedData&,hknpWeldingModifier::WeldingInfo&,hknpCdBody&,hknpCdBodyBase&,hknpManifold*,int)
	};
	static_assert(sizeof(hknpWeldingModifier) == 0x8);

	/**
	 * A hknpWeldingModifier of the engine's. It adds no fields to hknpWeldingModifier.
	 */
	class __declspec(novtable) hknpMotionWeldingModifier :
		public hknpWeldingModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMotionWeldingModifier };
		static constexpr auto VTABLE{ VTABLE::hknpMotionWeldingModifier };
	};
	static_assert(sizeof(hknpMotionWeldingModifier) == 0x8);

	/**
	 * A hknpWeldingModifier of the engine's. It adds no fields to hknpWeldingModifier.
	 */
	class __declspec(novtable) hknpNeighborWeldingModifier :
		public hknpWeldingModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpNeighborWeldingModifier };
		static constexpr auto VTABLE{ VTABLE::hknpNeighborWeldingModifier };
	};
	static_assert(sizeof(hknpNeighborWeldingModifier) == 0x8);

	/**
	 * A hknpWeldingModifier of the engine's. It adds no fields to hknpWeldingModifier.
	 */
	class __declspec(novtable) hknpTriangleWeldingModifier :
		public hknpWeldingModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTriangleWeldingModifier };
		static constexpr auto VTABLE{ VTABLE::hknpTriangleWeldingModifier };
	};
	static_assert(sizeof(hknpTriangleWeldingModifier) == 0x8);
}
