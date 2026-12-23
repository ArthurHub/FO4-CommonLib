#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) IPathSmootherRayCast
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathSmootherRayCast };
		static constexpr auto VTABLE{ VTABLE::IPathSmootherRayCast };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(IPathSmootherRayCast) == 0x8);
}
