#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSAnimationGraphLoadScrapper
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAnimationGraphLoadScrapper };
		static constexpr auto VTABLE{ VTABLE::BSAnimationGraphLoadScrapper };

		// add
		virtual ~BSAnimationGraphLoadScrapper();  // 00
		virtual void Unk_01();                    // 01
	};
	static_assert(sizeof(BSAnimationGraphLoadScrapper) == 0x8);
}
