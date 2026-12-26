#pragma once

namespace RE
{
	class NiPoint3;
	class TESObjectREFR;

	namespace SplineUtils
	{
		inline void DisconnectSpline(TESObjectREFR& a_spline)
		{
			using func_t = decltype(&DisconnectSpline);
			static REL::Relocation<func_t> func{ REL::RelocationID(750682, 2195074) };
			return func(a_spline);
		}

		inline void ConnectSpline(TESObjectREFR* akEndpoint1, int32_t linkType1, TESObjectREFR* akEndpoint2, int32_t linkType2, TESObjectREFR* akWireRef)
		{
			using func_t = decltype(&ConnectSpline);
			static REL::Relocation<func_t> func{ REL::VariantID(59311, 2195073, 0x210760) };
			return func(akEndpoint1, linkType1, akEndpoint2, linkType2, akWireRef);
		}

		/**
		 * Where a wire is tied to the object: the connect point of its link type (0 P-WS-Snap, 1 P-WS-Input, 2 P-WS-Output) in the
		 * world, or the reference's position without one.
		 */
		inline void GetSplineSnapPointLocation(TESObjectREFR& a_ref, std::uint32_t a_point, NiPoint3& a_location)
		{
			using func_t = decltype(&GetSplineSnapPointLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1195302, 2195066) };  // VR: checked
			return func(a_ref, a_point, a_location);
		}
	}
}
