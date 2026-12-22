#pragma once

namespace RE
{
	namespace GameScript::Internal
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) IProfileCallQuery
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Internal__IProfileCallQuery };
			static constexpr auto VTABLE{ VTABLE::GameScript__Internal__IProfileCallQuery };

			// add
			virtual void Unk_00();  // 00
			virtual void Unk_01();  // 01
			virtual void Unk_02();  // 02
			virtual void Unk_03();  // 03
		};
		static_assert(sizeof(IProfileCallQuery) == 0x8);
	}
}
