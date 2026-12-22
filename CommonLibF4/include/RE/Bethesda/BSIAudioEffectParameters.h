#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIAudioEffectParameters
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIAudioEffectParameters };
		static constexpr auto VTABLE{ VTABLE::BSIAudioEffectParameters };

		// add
		virtual ~BSIAudioEffectParameters();  // 00
		virtual void Unk_01();                // 01
		virtual void Unk_02();                // 02
		virtual void Unk_03();                // 03
		virtual void Unk_04();                // 04
		virtual void Unk_05();                // 05
		virtual void Unk_06();                // 06
		virtual void Unk_07();                // 07
	};
	static_assert(sizeof(BSIAudioEffectParameters) == 0x8);
}
