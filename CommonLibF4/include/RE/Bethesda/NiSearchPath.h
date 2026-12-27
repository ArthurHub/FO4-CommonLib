#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSearchPath
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSearchPath };
		static constexpr auto VTABLE{ VTABLE::NiSearchPath };

		// add
		virtual ~NiSearchPath();  // 00
		virtual void Unk_01();    // 01
		virtual void Unk_02();    // 02

		// members
		std::uint8_t unk08[0x210];  // 08
	};
	static_assert(sizeof(NiSearchPath) == 0x218);

	/**
	 * A NiSearchPath of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSSearchPath :
		public NiSearchPath  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSearchPath };
		static constexpr auto VTABLE{ VTABLE::BSSearchPath };

		// add
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(BSSearchPath) == 0x218);
}
