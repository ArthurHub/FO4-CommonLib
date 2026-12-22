#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) ITextureDB
	{
	public:
		static constexpr auto RTTI{ RTTI::ITextureDB };
		static constexpr auto VTABLE{ VTABLE::ITextureDB };

		// add
		virtual ~ITextureDB();  // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(ITextureDB) == 0x8);
}
