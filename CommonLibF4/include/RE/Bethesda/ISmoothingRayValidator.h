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
}
