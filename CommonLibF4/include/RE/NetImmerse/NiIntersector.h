#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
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
		std::uint8_t unk08[0x38];  // 08
	};
	static_assert(sizeof(NiIntersector) == 0x40);

	/**
	 * A NiIntersector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBoxSphereIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoxSphereIntersector };
		static constexpr auto VTABLE{ VTABLE::NiBoxSphereIntersector };

		// members
		std::uint8_t unk40[0x20];  // 40
	};
	static_assert(sizeof(NiBoxSphereIntersector) == 0x60);

	/**
	 * A NiIntersector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiCapsuleCapsuleIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleCapsuleIntersector };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleCapsuleIntersector };

		// members
		std::uint8_t unk40[0x20];  // 40
	};
	static_assert(sizeof(NiCapsuleCapsuleIntersector) == 0x60);

	/**
	 * A NiIntersector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiCapsuleSphereIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleSphereIntersector };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleSphereIntersector };

		// members
		std::uint8_t unk40[0x18];  // 40
	};
	static_assert(sizeof(NiCapsuleSphereIntersector) == 0x58);

	/**
	 * A NiIntersector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiCapsuleTriIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleTriIntersector };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleTriIntersector };

		// members
		std::uint8_t unk40[0x38];  // 40
	};
	static_assert(sizeof(NiCapsuleTriIntersector) == 0x78);

	/**
	 * A NiIntersector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSphereTriIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSphereTriIntersector };
		static constexpr auto VTABLE{ VTABLE::NiSphereTriIntersector };

		// members
		std::uint8_t unk40[0x38];  // 40
	};
	static_assert(sizeof(NiSphereTriIntersector) == 0x78);

	/**
	 * A NiIntersector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBoxCapsuleIntersector :
		public NiIntersector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoxCapsuleIntersector };
		static constexpr auto VTABLE{ VTABLE::NiBoxCapsuleIntersector };

		// members
		std::uint8_t unk40[0x20];  // 40
	};
	static_assert(sizeof(NiBoxCapsuleIntersector) == 0x60);
}
