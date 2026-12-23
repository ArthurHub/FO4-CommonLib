#pragma once

namespace RE
{
	/**
	 * The engine's typed form of a procedure-tree item or a world location: Base's interface, with the item's own
	 * type (T) answering the type query. It adds no virtual function and no member: an instantiation is Base's size.
	 */
	template <class T, class Base>
	class __declspec(novtable) BGSTypedItem :
		public Base  // 00
	{
	public:
		using value_type = T;
	};
}
