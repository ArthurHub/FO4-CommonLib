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
		virtual void Visit();   // 01 - PDB: BGSVisitProceduresInitActorLocation::Visit(IProcedure*,BGSProcessContext&)
	};
	static_assert(sizeof(IVisitProcedures) == 0x8);

	/**
	 * A IVisitProcedures of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSVisitProceduresCheckGuardWarnTarget :
		public IVisitProcedures  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSVisitProceduresCheckGuardWarnTarget };
		static constexpr auto VTABLE{ VTABLE::BGSVisitProceduresCheckGuardWarnTarget };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BGSVisitProceduresCheckGuardWarnTarget) == 0x18);

	/**
	 * A IVisitProcedures of the engine's. It adds no fields to IVisitProcedures.
	 */
	class __declspec(novtable) BGSVisitProceduresInitActorAnimPose :
		public IVisitProcedures  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSVisitProceduresInitActorAnimPose };
		static constexpr auto VTABLE{ VTABLE::BGSVisitProceduresInitActorAnimPose };
	};
	static_assert(sizeof(BGSVisitProceduresInitActorAnimPose) == 0x8);

	/**
	 * A IVisitProcedures of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSVisitProceduresInitActorLocation :
		public IVisitProcedures  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSVisitProceduresInitActorLocation };
		static constexpr auto VTABLE{ VTABLE::BGSVisitProceduresInitActorLocation };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(BGSVisitProceduresInitActorLocation) == 0x28);

	/**
	 * A IVisitProcedures of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSVisitProceduresProcess :
		public IVisitProcedures  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSVisitProceduresProcess };
		static constexpr auto VTABLE{ VTABLE::BGSVisitProceduresProcess };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSVisitProceduresProcess) == 0x10);
}
