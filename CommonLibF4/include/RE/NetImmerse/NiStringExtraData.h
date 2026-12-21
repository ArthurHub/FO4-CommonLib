#pragma once

#include "RE/NetImmerse/NiExtraData.h"

namespace RE
{
	class __declspec(novtable) NiStringExtraData :
		public NiExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStringExtraData };
		static constexpr auto VTABLE{ VTABLE::NiStringExtraData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiStringExtraData };

		NiStringExtraData() { stl::emplace_vtable(this); }

		NiStringExtraData(const BSFixedString& a_name, const BSFixedString& a_value) :
			NiExtraData(a_name), data(a_value)
		{
			stl::emplace_vtable(this);
		}

		[[nodiscard]] const BSFixedString& GetValue() const noexcept { return data; }
		void                               SetValue(const BSFixedString& a_value) { data = a_value; }

		// members
		BSFixedString data;  // 18
	};
	static_assert(sizeof(NiStringExtraData) == 0x20);
}
