#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIAudioEffectVisitorBase
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIAudioEffectVisitorBase };
		static constexpr auto VTABLE{ VTABLE::BSIAudioEffectVisitorBase };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(BSIAudioEffectVisitorBase) == 0x8);
}
