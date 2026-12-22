#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) MobIterOperator
	{
	public:
		static constexpr auto RTTI{ RTTI::MobIterOperator };
		static constexpr auto VTABLE{ VTABLE::MobIterOperator };

		// add
		virtual ~MobIterOperator();  // 00
		virtual void Unk_01();       // 01
	};
	static_assert(sizeof(MobIterOperator) == 0x8);
}
