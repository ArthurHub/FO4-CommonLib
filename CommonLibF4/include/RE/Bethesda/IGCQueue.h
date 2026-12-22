#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IGCQueue
	{
	public:
		static constexpr auto RTTI{ RTTI::IGCQueue };
		static constexpr auto VTABLE{ VTABLE::IGCQueue };

		// add
		virtual ~IGCQueue();    // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
	};
	static_assert(sizeof(IGCQueue) == 0x8);
}
