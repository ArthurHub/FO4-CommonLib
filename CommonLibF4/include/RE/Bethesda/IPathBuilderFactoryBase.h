#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPathBuilderFactoryBase
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathBuilderFactoryBase };
		static constexpr auto VTABLE{ VTABLE::IPathBuilderFactoryBase };

		// add
		virtual ~IPathBuilderFactoryBase();                                                                                                 // 00
		virtual bool BuildPath(BSTSmartPointer<BSPathingRequest>& a_pathingRequest, BSTSmartPointer<BSPathingSolution> a_pathingSolution);  // 01
	};
	static_assert(sizeof(IPathBuilderFactoryBase) == 0x8);
}
