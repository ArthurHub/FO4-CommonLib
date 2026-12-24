#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaAnimationControl :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimationControl };
		static constexpr auto VTABLE{ VTABLE::hkaAnimationControl };

		// add
		virtual void Unk_04();                                 // 04
		virtual void Unk_05();                                 // 05
		virtual void SampleTracks();                           // 06 - PDB: hkaDefaultAnimationControl::sampleTracks(hkQsTransformf*,float*)
		virtual void SamplePartialTracks();                    // 07 - PDB: hkaAnimationControl::samplePartialTracks(uint,hkQsTransformf*,uint,float*)
		virtual void GetExtractedMotionDeltaReferenceFrame();  // 08 - PDB: hkaAnimationControl::getExtractedMotionDeltaReferenceFrame(float,hkQsTransformf&)
		virtual void Unk_09();                                 // 09
		virtual void Unk_0A();                                 // 0A
		virtual void Unk_0B();                                 // 0B
		virtual void Unk_0C();                                 // 0C
		virtual void Unk_0D();                                 // 0D
		virtual void Unk_0E();                                 // 0E
		virtual void Unk_0F();                                 // 0F
		virtual void Unk_10();                                 // 10
		virtual void Unk_11();                                 // 11

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(hkaAnimationControl) == 0x58);

	/**
	 * A hkaAnimationControl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaDefaultAnimationControl :
		public hkaAnimationControl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDefaultAnimationControl };
		static constexpr auto VTABLE{ VTABLE::hkaDefaultAnimationControl };

		// members
		std::uint8_t unk58[0x68];  // 58
	};
	static_assert(sizeof(hkaDefaultAnimationControl) == 0xC0);
}
