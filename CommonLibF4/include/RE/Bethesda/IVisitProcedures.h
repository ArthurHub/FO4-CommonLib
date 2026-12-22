#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IVisitProcedures
	{
	public:
		static constexpr auto RTTI{ RTTI::IVisitProcedures };
		static constexpr auto VTABLE{ VTABLE::IVisitProcedures };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(IVisitProcedures) == 0x8);
}
