#pragma once

namespace RE
{
	class hkClass;

	/**
	 * An object of any reflected class, with that class.
	 */
	struct hkVariant
	{
	public:
		// members
		void*          object;  // 0
		const hkClass* type;    // 8
	};
	static_assert(sizeof(hkVariant) == 0x10);
}
