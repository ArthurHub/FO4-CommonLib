#pragma once

#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class CombatNavmeshSearch;
	class CombatPathingRequest;
	class ScrapHeap;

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
	 * A IPathBuilder of the engine's.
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
		BSTSmartPointer<CombatPathingRequest> request;         // 08
		BSTSmartPointer<BSPathingSolution>    solution;        // 10
		BSPathingLocation                     startLocation;   // 18
		std::uint32_t                         state;           // 48
		std::uint32_t                         stage;           // 4C
		CombatNavmeshSearch*                  search;          // 50
		std::uint8_t                          navmeshLock[8];  // 58 - a read lock on the expired navmeshes, first a byte: held
		std::uint8_t                          badLinks[0x18];  // 60 - a BSTArray: the triangle edges that can't be passed
		std::uint32_t                         retryCount;      // 78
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
	 * A CombatPathBuilder of the engine's.
	 */
	class __declspec(novtable) CombatPathBuilderOpen :
		public CombatPathBuilder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathBuilderOpen };
		static constexpr auto VTABLE{ VTABLE::CombatPathBuilderOpen };

		// members
		std::uint8_t rayCastPath[0x88];  // 80
		NiPoint3     destination;        // 108
	};
	static_assert(sizeof(CombatPathBuilderOpen) == 0x118);

	/**
	 * A IPathBuilder of the engine's.
	 */
	class __declspec(novtable) BSPathBuilder :
		public IPathBuilder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathBuilder };
		static constexpr auto VTABLE{ VTABLE::BSPathBuilder };

		// members
		BSPathingLocation                  startLocation;  // 08
		BSTSmartPointer<BSPathingRequest>  request;        // 38
		BSTSmartPointer<BSPathingSolution> solution;       // 40
		ScrapHeap*                         scrapHeap;      // 48
		bool                               pathUpdate;     // 50
	};
	static_assert(sizeof(BSPathBuilder) == 0x58);

	/**
	 * A CombatPathBuilder of the engine's.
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
		BSPathingLocation goalLocation;           // 80
		NiPoint3          goalRadiusLocation;     // B0
		float             goalRadiusOverride;     // BC
		std::uint8_t      rayCastPaths[2][0x88];  // C0 - from the start and from the goal
	};
	static_assert(sizeof(CombatPathBuilderStandard) == 0x1D0);
}
