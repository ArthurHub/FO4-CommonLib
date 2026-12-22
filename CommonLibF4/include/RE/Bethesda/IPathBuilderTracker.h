#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPathBuilderTracker
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathBuilderTracker };
		static constexpr auto VTABLE{ VTABLE::IPathBuilderTracker };

		// add
		virtual ~IPathBuilderTracker();  // 00
		virtual void Unk_01();           // 01
		virtual void Unk_02();           // 02
		virtual void Unk_03();           // 03
	};
	static_assert(sizeof(IPathBuilderTracker) == 0x8);
}
