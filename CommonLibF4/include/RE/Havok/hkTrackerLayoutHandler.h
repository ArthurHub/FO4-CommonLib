#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkTrackerLayoutHandler :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerLayoutHandler };

		// add
		virtual void GetReferences();  // 04 - PDB: hkTrackerArrayLayoutHandler::getReferences(hkTrackerLayoutBlock*,void*,hkTrackerTypeTreeNode*,hkTrackerLayoutCalculator*,hkArray<hkTrackerLayoutBlock*,hkContainerTempAllocator>&)
		virtual void GetSize();        // 05 - PDB: hkTrackerArrayLayoutHandler::getSize(hkTrackerTypeTreeNode*,hkTrackerLayoutCalculator*)
	};
	static_assert(sizeof(hkTrackerLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerArrayLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerArrayLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerArrayLayoutHandler };
	};
	static_assert(sizeof(hkTrackerArrayLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerEnumLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerEnumLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerEnumLayoutHandler };
	};
	static_assert(sizeof(hkTrackerEnumLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerFlagsLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerFlagsLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerFlagsLayoutHandler };
	};
	static_assert(sizeof(hkTrackerFlagsLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerJobQueueDynamicDataLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerJobQueueDynamicDataLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerJobQueueDynamicDataLayoutHandler };
	};
	static_assert(sizeof(hkTrackerJobQueueDynamicDataLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerJobQueueLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerJobQueueLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerJobQueueLayoutHandler };
	};
	static_assert(sizeof(hkTrackerJobQueueLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerPadSpuLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerPadSpuLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerPadSpuLayoutHandler };
	};
	static_assert(sizeof(hkTrackerPadSpuLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerPointerMapLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerPointerMapLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerPointerMapLayoutHandler };
	};
	static_assert(sizeof(hkTrackerPointerMapLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerQueueLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerQueueLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerQueueLayoutHandler };
	};
	static_assert(sizeof(hkTrackerQueueLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerRefPtrLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerRefPtrLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerRefPtrLayoutHandler };
	};
	static_assert(sizeof(hkTrackerRefPtrLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerSetLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerSetLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerSetLayoutHandler };
	};
	static_assert(sizeof(hkTrackerSetLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerStringMapLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerStringMapLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerStringMapLayoutHandler };
	};
	static_assert(sizeof(hkTrackerStringMapLayoutHandler) == 0x10);

	/**
	 * A hkTrackerLayoutHandler of the engine's. It adds no fields to hkTrackerLayoutHandler.
	 */
	class __declspec(novtable) hkTrackerStringPtrLayoutHandler :
		public hkTrackerLayoutHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTrackerStringPtrLayoutHandler };
		static constexpr auto VTABLE{ VTABLE::hkTrackerStringPtrLayoutHandler };
	};
	static_assert(sizeof(hkTrackerStringPtrLayoutHandler) == 0x10);
}
