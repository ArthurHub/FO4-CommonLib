#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IiStateTaggingListenerSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IiStateTaggingListenerSingleton };
		static constexpr auto VTABLE{ VTABLE::IiStateTaggingListenerSingleton };

		// add
		virtual ~IiStateTaggingListenerSingleton();  // 00
		virtual void Unk_01();                       // 01
		virtual void Unk_02();                       // 02
	};
	static_assert(sizeof(IiStateTaggingListenerSingleton) == 0x8);
}
