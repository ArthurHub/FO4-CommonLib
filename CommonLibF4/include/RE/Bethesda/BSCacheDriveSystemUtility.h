#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCacheDriveSystemUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCacheDriveSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSCacheDriveSystemUtility };

		// add
		virtual ~BSCacheDriveSystemUtility();  // 00
		virtual void Unk_01();                 // 01
		virtual void Unk_02();                 // 02
		virtual void Unk_03();                 // 03

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BSCacheDriveSystemUtility) == 0x20);
}
