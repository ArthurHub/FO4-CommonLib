#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) NiBoundingVolume
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoundingVolume };
		static constexpr auto VTABLE{ VTABLE::NiBoundingVolume };

		// add
		virtual void LoadBinary(NiStream& a_stream);                     // 00
		virtual void SaveBinary();                                       // 01 - PDB: NiBoundingVolume::SaveBinary(NiStream&)
		virtual ~NiBoundingVolume();                                     // 02
		virtual void Unk_03();                                           // 03
		virtual void Unk_04();                                           // 04
		virtual void UpdateWorldData();                                  // 05 - PDB: NiBoxBV::UpdateWorldData(NiBoundingVolume&,NiTransform&)
		virtual void Create();                                           // 06 - PDB: NiCapsuleBV::Create(void)
		virtual void Clone();                                            // 07 - PDB: NiBoxBV::Clone(void)
		virtual void Unk_08();                                           // 08
		virtual bool operator==(const NiBoundingVolume& a_other) const;  // 09
		virtual bool operator!=(const NiBoundingVolume& a_other) const;  // 0A
	};
	static_assert(sizeof(NiBoundingVolume) == 0x8);

	/**
	 * A NiBoundingVolume of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiBoxBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoxBV };
		static constexpr auto VTABLE{ VTABLE::NiBoxBV };

		// members
		std::uint8_t unk08[0x40];  // 08
	};
	static_assert(sizeof(NiBoxBV) == 0x48);

	/**
	 * A NiBoundingVolume of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiCapsuleBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleBV };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleBV };

		// members
		std::uint8_t unk08[0x38];  // 08
	};
	static_assert(sizeof(NiCapsuleBV) == 0x40);

	/**
	 * A NiBoundingVolume of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiHalfSpaceBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiHalfSpaceBV };
		static constexpr auto VTABLE{ VTABLE::NiHalfSpaceBV };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(NiHalfSpaceBV) == 0x28);

	/**
	 * A NiBoundingVolume of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiSphereBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSphereBV };
		static constexpr auto VTABLE{ VTABLE::NiSphereBV };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(NiSphereBV) == 0x18);

	/**
	 * A NiBoundingVolume of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiUnionBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiUnionBV };
		static constexpr auto VTABLE{ VTABLE::NiUnionBV };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(NiUnionBV) == 0x28);
}
