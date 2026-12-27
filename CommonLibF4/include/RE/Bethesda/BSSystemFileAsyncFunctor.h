#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSystemFileAsyncFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSystemFileAsyncFunctor };
		static constexpr auto VTABLE{ VTABLE::BSSystemFileAsyncFunctor };

		// add
		virtual ~BSSystemFileAsyncFunctor();  // 00
		virtual void Unk_01();                // 01

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(BSSystemFileAsyncFunctor) == 0x30);
}
