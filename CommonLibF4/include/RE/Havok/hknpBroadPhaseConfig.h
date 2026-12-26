#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpBroadPhaseConfig :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBroadPhaseConfig };
		static constexpr auto VTABLE{ VTABLE::hknpBroadPhaseConfig };

		struct Layer
		{
		public:
			// members
			std::uint32_t collideWithLayerMask;  // 00
			hkBool        isVolatile;            // 04
		};
		static_assert(sizeof(Layer) == 0x8);

		// add
		virtual void Unk_04();                                                                                              // 04
		virtual void Unk_05();                                                                                              // 05
		virtual void GetLayerIndices(hknpBodyId* a_bodyId, std::int32_t a_number, hknpBody* a_body, std::uint8_t* a_byte);  // 06
	};
	static_assert(sizeof(hknpBroadPhaseConfig) == 0x10);

	/**
	 * A hknpBroadPhaseConfig of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBSBroadPhaseConfig :
		public hknpBroadPhaseConfig  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSBroadPhaseConfig };
		static constexpr auto VTABLE{ VTABLE::hknpBSBroadPhaseConfig };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(hknpBSBroadPhaseConfig) == 0x48);

	/**
	 * A hknpBroadPhaseConfig of the engine's.
	 */
	class __declspec(novtable) hknpDefaultBroadPhaseConfig :
		public hknpBroadPhaseConfig  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDefaultBroadPhaseConfig };
		static constexpr auto VTABLE{ VTABLE::hknpDefaultBroadPhaseConfig };

		// members
		hknpBroadPhaseConfig::Layer layers[4];  // 10
	};
	static_assert(sizeof(hknpDefaultBroadPhaseConfig) == 0x30);
}
