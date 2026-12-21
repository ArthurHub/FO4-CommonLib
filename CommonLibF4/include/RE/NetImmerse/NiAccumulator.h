#pragma once

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiTPointerList.h"

namespace RE
{
	class BSGeometry;
	class NiBound;
	class NiCamera;
	class NiVisibleArray;

	// Gets the geometry a camera sees and orders it for drawing.
	class __declspec(novtable) NiAccumulator :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAccumulator };
		static constexpr auto VTABLE{ VTABLE::NiAccumulator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiAccumulator };

		// add
		void StartAccumulating(const NiCamera* a_camera)  // 28
		{
			REL::RelocateVirtual<decltype(&NiAccumulator::StartAccumulating)>(0x28, 0x2A, this, a_camera);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR has only these three of the flat game's six virtual functions, the last two with another signature.
		void FinishAccumulating(void* a_renderContext)  // VR 2B
		{
			REL::RelocateVirtual<decltype(&NiAccumulator::FinishAccumulating)>(0x2B, 0x2B, this, a_renderContext);
		}

		bool RegisterObject(BSGeometry* a_geometry, std::uint32_t a_unk)  // VR 2C
		{
			return REL::RelocateVirtual<decltype(&NiAccumulator::RegisterObject)>(0x2C, 0x2C, this, a_geometry, a_unk);
		}
#elif !defined(ENABLE_FALLOUT_VR)
		void FinishAccumulating()  // 29
		{
			REL::RelocateVirtual<decltype(&NiAccumulator::FinishAccumulating)>(0x29, 0x29, this);
		}

		void RegisterObjectArray(NiVisibleArray* a_array)  // 2A
		{
			REL::RelocateVirtual<decltype(&NiAccumulator::RegisterObjectArray)>(0x2A, 0x2A, this, a_array);
		}

		void StartGroupingAlphas(const NiBound* a_bound, bool a_unk)  // 2B
		{
			REL::RelocateVirtual<decltype(&NiAccumulator::StartGroupingAlphas)>(0x2B, 0x2B, this, a_bound, a_unk);
		}

		void StopGroupingAlphas()  // 2C
		{
			REL::RelocateVirtual<decltype(&NiAccumulator::StopGroupingAlphas)>(0x2C, 0x2C, this);
		}

		void RegisterObject(BSGeometry* a_geometry)  // 2D
		{
			REL::RelocateVirtual<decltype(&NiAccumulator::RegisterObject)>(0x2D, 0x2D, this, a_geometry);
		}
#endif

		// members
		const NiCamera* camera;  // 10
	};
	static_assert(sizeof(NiAccumulator) == 0x18);

#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
	// FO4VR has neither of these two: BSShaderAccumulator derives from NiAccumulator there.
	class __declspec(novtable) NiBackToFrontAccumulator :
		public NiAccumulator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBackToFrontAccumulator };
		static constexpr auto VTABLE{ VTABLE::NiBackToFrontAccumulator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBackToFrontAccumulator };

		// members
		NiTPointerList<BSGeometry*> items;        // 18
		std::int32_t                numItems;     // 30
		std::int32_t                maxItems;     // 34
		BSGeometry**                sortedItems;  // 38
		float*                      depths;       // 40
		std::int32_t                currItem;     // 48
	};
	static_assert(sizeof(NiBackToFrontAccumulator) == 0x50);

	class __declspec(novtable) NiAlphaAccumulator :
		public NiBackToFrontAccumulator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAlphaAccumulator };
		static constexpr auto VTABLE{ VTABLE::NiAlphaAccumulator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiAlphaAccumulator };

		// members
		bool observeNoSortHint;   // 50
		bool sortByClosestPoint;  // 51
		bool interfaceSort;       // 52
	};
	static_assert(sizeof(NiAlphaAccumulator) == 0x58);
#endif
}
