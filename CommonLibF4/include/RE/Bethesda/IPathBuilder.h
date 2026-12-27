#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPathBuilder
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathBuilder };
		static constexpr auto VTABLE{ VTABLE::IPathBuilder };

		// add
		virtual ~IPathBuilder();   // 00
		virtual bool BuildPath();  // 01
		virtual void Unk_02();     // 02
	};
	static_assert(sizeof(IPathBuilder) == 0x8);

	/**
	 * A IPathBuilder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatPathBuilder :
		public IPathBuilder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathBuilder };
		static constexpr auto VTABLE{ VTABLE::CombatPathBuilder };

		// add
		virtual void Unk_03();               // 03
		virtual void BuildPathStep();        // 04 - PDB: CombatPathBuilderCovered::BuildPathStep(void)
		virtual void FinishPath();           // 05 - PDB: CombatPathBuilder::FinishPath(void)
		virtual void CreateNavmeshSearch();  // 06 - PDB: CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::CreateNavmeshSearch(void)

		// members
		std::uint8_t unk08[0x78];  // 08
	};
	static_assert(sizeof(CombatPathBuilder) == 0x80);

	/**
	 * A CombatPathBuilder of the engine's. It adds no fields to CombatPathBuilder.
	 */
	class __declspec(novtable) CombatPathBuilderCovered :
		public CombatPathBuilder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathBuilderCovered };
		static constexpr auto VTABLE{ VTABLE::CombatPathBuilderCovered };
	};
	static_assert(sizeof(CombatPathBuilderCovered) == 0x80);

	/**
	 * A CombatPathBuilder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatPathBuilderOpen :
		public CombatPathBuilder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathBuilderOpen };
		static constexpr auto VTABLE{ VTABLE::CombatPathBuilderOpen };

		// members
		std::uint8_t unk80[0x98];  // 80
	};
	static_assert(sizeof(CombatPathBuilderOpen) == 0x118);

	/**
	 * A IPathBuilder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPathBuilder :
		public IPathBuilder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathBuilder };
		static constexpr auto VTABLE{ VTABLE::BSPathBuilder };

		// members
		std::uint8_t unk08[0x50];  // 08
	};
	static_assert(sizeof(BSPathBuilder) == 0x58);

	/**
	 * A CombatPathBuilder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatPathBuilderStandard :
		public CombatPathBuilder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathBuilderStandard };
		static constexpr auto VTABLE{ VTABLE::CombatPathBuilderStandard };

		// override (CombatPathBuilder)
		~CombatPathBuilderStandard() override;  // 00
		void Unk_03() override;                 // 03
		void BuildPathStep() override;          // 04
		void FinishPath() override;             // 05

		// members
		std::uint8_t unk80[0x150];  // 80
	};
	static_assert(sizeof(CombatPathBuilderStandard) == 0x1D0);
}
