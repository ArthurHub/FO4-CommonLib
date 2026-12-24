#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPathBuilderTracker
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathBuilderTracker };
		static constexpr auto VTABLE{ VTABLE::IPathBuilderTracker };

		// add
		virtual ~IPathBuilderTracker();  // 00
		virtual void Unk_01();           // 01
		virtual void Unk_02();           // 02
		virtual void Unk_03();           // 03
	};
	static_assert(sizeof(IPathBuilderTracker) == 0x8);

	/**
	 * An IPathBuilderTracker that tracks nothing: a static singleton. It adds no fields.
	 */
	class __declspec(novtable) NullPathBuilderTracker :
		public IPathBuilderTracker,                          // 00
		public BSTSingletonImplicit<NullPathBuilderTracker>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::NullPathBuilderTracker };
		static constexpr auto VTABLE{ VTABLE::NullPathBuilderTracker };
	};
	static_assert(sizeof(NullPathBuilderTracker) == 0x8);
}
