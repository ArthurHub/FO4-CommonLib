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
		virtual void Unk_01();              // 01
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
}
