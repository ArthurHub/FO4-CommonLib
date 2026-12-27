#pragma once

#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class NiBoxBV;
	class NiCapsuleBV;
	class NiSphereBV;

	/**
	 * Finds when and where two moving volumes touch.
	 */
	class __declspec(novtable) NiIntersector
	{
	public:
		static constexpr auto RTTI{ RTTI::NiIntersector };
		static constexpr auto VTABLE{ VTABLE::NiIntersector };

		// add
		virtual ~NiIntersector();                                                             // 00
		virtual void  Test();                                                                 // 01 - PDB: NiIntersector::Test(NiPoint3&,NiPoint3&)
		virtual void  Find();                                                                 // 02 - PDB: NiIntersector::Find(NiPoint3&,NiPoint3&)
		virtual float Pseudodistance(NiPoint3& a_point1, NiPoint3& a_point2, float a_value);  // 03
		virtual void  ComputeContactInformation();                                            // 04 - PDB: NiBoxSphereIntersector::ComputeContactInformation(NiPoint3&,NiPoint3&)

		// members
		float        maxTime;                  // 08
		float        derivativeTimeStep;       // 0C
		float        invDerivativeTimeStep;    // 10
		float        pseudodistanceThreshold;  // 14
		std::int32_t maxIterations;            // 18
		std::int32_t intersectionType;         // 1C
		float        contactTime;              // 20
		NiPoint3     contactPoint;             // 24
		NiPoint3     contactNormal;            // 30
	};
	static_assert(sizeof(NiIntersector) == 0x40);

	/**
	 * A NiIntersector of the engine's.
	 */
	class __declspec(novtable) NiBoxSphereIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoxSphereIntersector };
		static constexpr auto VTABLE{ VTABLE::NiBoxSphereIntersector };

		// members
		const NiBoxBV*    box;               // 40
		const NiSphereBV* sphere;            // 48
		float             invRadiusSqr;      // 50
		float             boxParameters[3];  // 54
	};
	static_assert(sizeof(NiBoxSphereIntersector) == 0x60);

	/**
	 * A NiIntersector of the engine's.
	 */
	class __declspec(novtable) NiCapsuleCapsuleIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleCapsuleIntersector };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleCapsuleIntersector };

		// members
		const NiCapsuleBV* capsule0;      // 40
		const NiCapsuleBV* capsule1;      // 48
		float              invRadiusSqr;  // 50
		float              parameter0;    // 54 - where on the capsules' segments the contact is
		float              parameter1;    // 58
	};
	static_assert(sizeof(NiCapsuleCapsuleIntersector) == 0x60);

	/**
	 * A NiIntersector of the engine's.
	 */
	class __declspec(novtable) NiCapsuleSphereIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleSphereIntersector };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleSphereIntersector };

		// members
		const NiCapsuleBV* capsule;       // 40
		const NiSphereBV*  sphere;        // 48
		float              invRadiusSqr;  // 50
		float              parameter;     // 54
	};
	static_assert(sizeof(NiCapsuleSphereIntersector) == 0x58);

	/**
	 * A NiIntersector of the engine's.
	 */
	class __declspec(novtable) NiCapsuleTriIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleTriIntersector };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleTriIntersector };

		// members
		const NiCapsuleBV* capsule;         // 40
		NiPoint3           triangle[3];     // 48 - a corner and the two edges from it
		float              invRadiusSqr;    // 6C
		float              edgeParameter0;  // 70
		float              edgeParameter1;  // 74
	};
	static_assert(sizeof(NiCapsuleTriIntersector) == 0x78);

	/**
	 * A NiIntersector of the engine's.
	 */
	class __declspec(novtable) NiSphereTriIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSphereTriIntersector };
		static constexpr auto VTABLE{ VTABLE::NiSphereTriIntersector };

		// members
		const NiSphereBV* sphere;          // 40
		NiPoint3          triangle[3];     // 48 - a corner and the two edges from it
		float             invRadiusSqr;    // 6C
		float             edgeParameter0;  // 70
		float             edgeParameter1;  // 74
	};
	static_assert(sizeof(NiSphereTriIntersector) == 0x78);

	/**
	 * A NiIntersector of the engine's.
	 */
	class __declspec(novtable) NiBoxCapsuleIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoxCapsuleIntersector };
		static constexpr auto VTABLE{ VTABLE::NiBoxCapsuleIntersector };

		// members
		const NiBoxBV*     box;               // 40
		const NiCapsuleBV* capsule;           // 48
		float              invRadiusSqr;      // 50
		float              boxParameters[3];  // 54
	};
	static_assert(sizeof(NiBoxCapsuleIntersector) == 0x60);
}
