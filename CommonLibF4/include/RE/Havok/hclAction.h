#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hclSimClothInstance;
	class hkVector4f;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hclAction :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclAction };
		static constexpr auto VTABLE{ VTABLE::hclAction };

		// add
		virtual void apply(hclSimClothInstance* a_simClothInstance, float a_timeStep, hkVector4f* a_forceAccumulatorInOut) const;  // 04
		virtual void Unk_05();                                                                                                     // 05
		virtual void Unk_06();                                                                                                     // 06
	};
	static_assert(sizeof(hclAction) == 0x10);

	/**
	 * A hclAction of the engine's.
	 */
	class __declspec(novtable) hclSimpleWindAction :
		public hclAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimpleWindAction };
		static constexpr auto VTABLE{ VTABLE::hclSimpleWindAction };

		// add
		virtual void Unk_07();  // 07

		// members
		hkVector4f windDirection;  // 10
		float      windMinSpeed;   // 20
		float      windMaxSpeed;   // 24
		float      windFrequency;  // 28
		float      maximumDrag;    // 2C
		hkVector4f airVelocity;    // 30
		float      currentTime;    // 40
	};
	static_assert(sizeof(hclSimpleWindAction) == 0x50);

	/**
	 * A hclSimpleWindAction of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBSClothParameterizedWindAction :
		public hclSimpleWindAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBSClothParameterizedWindAction };
		static constexpr auto VTABLE{ VTABLE::hclBSClothParameterizedWindAction };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(hclBSClothParameterizedWindAction) == 0x60);
}
