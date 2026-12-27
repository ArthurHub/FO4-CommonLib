#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) ISmoothingRayValidator
	{
	public:
		static constexpr auto RTTI{ RTTI::ISmoothingRayValidator };
		static constexpr auto VTABLE{ VTABLE::ISmoothingRayValidator };

		// add
		virtual ~ISmoothingRayValidator();  // 00
		virtual bool ValidateZDelta();      // 01 - PDB: GroundPathRayValidator::ValidateZDelta(BSPathSmootherPOV const &,BSPathSmootherPOV const &)
		virtual void Unk_02();              // 02
	};
	static_assert(sizeof(ISmoothingRayValidator) == 0x8);

	/**
	 * A ISmoothingRayValidator of the engine's. It adds no fields to ISmoothingRayValidator.
	 */
	struct __declspec(novtable) WaterPathRayValidator :
		public ISmoothingRayValidator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WaterPathRayValidator };
		static constexpr auto VTABLE{ VTABLE::WaterPathRayValidator };
	};
	static_assert(sizeof(WaterPathRayValidator) == 0x8);

	/**
	 * A ISmoothingRayValidator of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) GroundPathRayValidator :
		public ISmoothingRayValidator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GroundPathRayValidator };
		static constexpr auto VTABLE{ VTABLE::GroundPathRayValidator };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(GroundPathRayValidator) == 0x10);
}
