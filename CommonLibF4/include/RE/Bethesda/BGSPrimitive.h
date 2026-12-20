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
}
