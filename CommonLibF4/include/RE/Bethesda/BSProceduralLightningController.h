#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTimeController.h"

namespace RE
{
	class BSDynamicTriShape;
	class BSProceduralLightningTasklet;
	class NiInterpolator;
	class NiShadeProperty;

	/**
	 * A NiInterpController of the engine's.
	 */
	class __declspec(novtable) BSProceduralLightningController :
		public NiInterpController,                    // 00
		public BSTEventSource<BSProceduralGeomEvent>  // 48
	{
	public:
		static constexpr auto RTTI{ RTTI::BSProceduralLightningController };
		static constexpr auto VTABLE{ VTABLE::BSProceduralLightningController };

		// members
		BSDynamicTriShape*            shape;             // A0 - counted
		std::uint64_t                 unk0A8;            // A8
		std::uint8_t                  lightning[0x70];   // B0 - the bolt's vertices, UVs, colors, triangles and branches
		NiShadeProperty*              shaderProperty;    // 120 - counted
		NiInterpolator*               interpolators[9];  // 128 - counted: when to make and to change it, its width and its arcs
		std::uint8_t                  unk170[0x28];      // 170 - what the bolt is made and animated from
		BSProceduralLightningTasklet* tasklet;           // 198
		bool                          lastGeneration;    // 1A0
		bool                          lastMutation;      // 1A1
		std::uint64_t                 unk1A8;            // 1A8
	};
	static_assert(sizeof(BSProceduralLightningController) == 0x1B0);
}
