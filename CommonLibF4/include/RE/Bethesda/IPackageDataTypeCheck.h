#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPackageDataTypeCheck
	{
	public:
		static constexpr auto RTTI{ RTTI::IPackageDataTypeCheck };
		static constexpr auto VTABLE{ VTABLE::IPackageDataTypeCheck };

		// add
		virtual ~IPackageDataTypeCheck();  // 00
		virtual void GetTypeName();        // 01 - PDB: BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>::GetTypeName(void)
		virtual void Unk_02();             // 02
	};
	static_assert(sizeof(IPackageDataTypeCheck) == 0x8);
}
