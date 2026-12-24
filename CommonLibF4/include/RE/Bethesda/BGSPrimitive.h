#pragma once

#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSFadeNode;
	class BSMultiBoundShape;
	class NiColorA;

	class __declspec(novtable) BGSPrimitive
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPrimitive };
		static constexpr auto VTABLE{ VTABLE::BGSPrimitive };

		enum class PRIMITIVE_TYPE
		{
			kNone,
			kBox,
			kSphere,
			kPlane,
			kLine,
			kEllipsoid
		};

		virtual ~BGSPrimitive();  // 00

		// add
		virtual void SetColor(const NiColorA& a_color) = 0;  // 01
		virtual void SetRadii(const NiPoint3& a_radii) = 0;  // 02
		// From the primitive's own center. An ellipsoid is tested as a sphere of its x radius, whatever the other two are.
		virtual bool               IsInside(const NiPoint3& a_point) const = 0;                                             // 03
		virtual BSMultiBoundShape* MakeMultiBoundShape([[maybe_unused]] const NiPoint3& a_angle) const { return nullptr; }  // 04

		// A new primitive of that type, the caller's to delete; null for kNone. A sphere and a line use only a_radii.x.
		[[nodiscard]] static BGSPrimitive* CreateAbstract(PRIMITIVE_TYPE a_type, const NiPoint3& a_radii, const NiColorA& a_color)
		{
			using func_t = decltype(&BGSPrimitive::CreateAbstract);
			static REL::Relocation<func_t> func{ REL::RelocationID(1095144, 2194290) };  // VR: tested
			return func(a_type, a_radii, a_color);
		}

		// members
		REX::EnumSet<PRIMITIVE_TYPE, std::int32_t> type;   // 08
		NiPoint3                                   radii;  // 0C
		NiPointer<BSFadeNode>                      node;   // 18
	};
	static_assert(sizeof(BGSPrimitive) == 0x20);

	/**
	 * A BGSPrimitive of the engine's. It adds no fields to BGSPrimitive.
	 */
	class __declspec(novtable) BGSPrimitivePlane :
		public BGSPrimitive  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPrimitivePlane };
		static constexpr auto VTABLE{ VTABLE::BGSPrimitivePlane };

		// add
		virtual void MakeOcclusionPlane();  // 05 - PDB: BGSPrimitivePlane::MakeOcclusionPlane(void)
		virtual void MakePortal();          // 06 - PDB: BGSPrimitivePlane::MakePortal(void)
	};
	static_assert(sizeof(BGSPrimitivePlane) == 0x20);

	/**
	 * A BGSPrimitive of the engine's. It adds no fields to BGSPrimitive.
	 */
	class __declspec(novtable) BGSPrimitiveBox :
		public BGSPrimitive  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPrimitiveBox };
		static constexpr auto VTABLE{ VTABLE::BGSPrimitiveBox };

		// add
		virtual void MakeOcclusionBox();  // 05 - PDB: BGSPrimitiveBox::MakeOcclusionBox(NiPoint3&)
	};
	static_assert(sizeof(BGSPrimitiveBox) == 0x20);

	/**
	 * A BGSPrimitiveBox of the engine's. It adds no fields to BGSPrimitiveBox.
	 */
	class __declspec(novtable) BGSPrimitiveLine :
		public BGSPrimitiveBox  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPrimitiveLine };
		static constexpr auto VTABLE{ VTABLE::BGSPrimitiveLine };
	};
	static_assert(sizeof(BGSPrimitiveLine) == 0x20);

	/**
	 * A BGSPrimitive of the engine's. It adds no fields to BGSPrimitive.
	 */
	class __declspec(novtable) BGSPrimitiveSphere :
		public BGSPrimitive  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPrimitiveSphere };
		static constexpr auto VTABLE{ VTABLE::BGSPrimitiveSphere };
	};
	static_assert(sizeof(BGSPrimitiveSphere) == 0x20);

	/**
	 * A BGSPrimitiveSphere of the engine's. It adds no fields to BGSPrimitiveSphere.
	 */
	class __declspec(novtable) BGSPrimitiveEllipsoid :
		public BGSPrimitiveSphere  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPrimitiveEllipsoid };
		static constexpr auto VTABLE{ VTABLE::BGSPrimitiveEllipsoid };
	};
	static_assert(sizeof(BGSPrimitiveEllipsoid) == 0x20);
}
