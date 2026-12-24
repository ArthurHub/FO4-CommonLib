#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped (0x18 by its sized delete on all four runtimes).
	 */
	class __declspec(novtable) hkaAnimatedReferenceFrame :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimatedReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaAnimatedReferenceFrame };

		// add
		virtual void Unk_04();                  // 04
		virtual void GetDeltaReferenceFrame();  // 05 - PDB: hkaDefaultAnimatedReferenceFrame::getDeltaReferenceFrame(float,float,int,hkQsTransformf&,float,float)
		virtual void Unk_06();                  // 06

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkaAnimatedReferenceFrame) == 0x18);

	/**
	 * A hkaAnimatedReferenceFrame of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaDefaultAnimatedReferenceFrame :
		public hkaAnimatedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDefaultAnimatedReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaDefaultAnimatedReferenceFrame };

		// members
		std::uint8_t unk18[0x48];  // 18
	};
	static_assert(sizeof(hkaDefaultAnimatedReferenceFrame) == 0x60);

	/**
	 * A hkaDefaultAnimatedReferenceFrame of the engine's. It adds no fields to hkaDefaultAnimatedReferenceFrame.
	 */
	class __declspec(novtable) hkaParameterizedReferenceFrame :
		public hkaDefaultAnimatedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaParameterizedReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaParameterizedReferenceFrame };

		// add
		virtual void GetParameters();  // 07 - PDB: hkaAngularReferenceFrame::getParameters(hkVector4f&)
		virtual void Unk_08();         // 08
	};
	static_assert(sizeof(hkaParameterizedReferenceFrame) == 0x60);

	/**
	 * A hkaParameterizedReferenceFrame of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaAngularReferenceFrame :
		public hkaParameterizedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAngularReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaAngularReferenceFrame };

		// members
		std::uint8_t unk60[0x10];  // 60
	};
	static_assert(sizeof(hkaAngularReferenceFrame) == 0x70);

	/**
	 * A hkaParameterizedReferenceFrame of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaDirectionalReferenceFrame :
		public hkaParameterizedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDirectionalReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaDirectionalReferenceFrame };

		// members
		std::uint8_t unk60[0x10];  // 60
	};
	static_assert(sizeof(hkaDirectionalReferenceFrame) == 0x70);

	/**
	 * A hkaDefaultAnimatedReferenceFrame of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaParameterizedAnimationReferenceFrame :
		public hkaDefaultAnimatedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaParameterizedAnimationReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaParameterizedAnimationReferenceFrame };

		// members
		std::uint8_t unk60[0x20];  // 60
	};
	static_assert(sizeof(hkaParameterizedAnimationReferenceFrame) == 0x80);
}
