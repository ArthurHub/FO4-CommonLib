#pragma once

#include "RE/Bethesda/BSGeometry.h"
#include "RE/Bethesda/BSNiNode.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSThread.h"
#include "RE/NetImmerse/NiRefObject.h"

// The NVIDIA Flex weapon debris of flat Fallout 4. Fallout 4 VR has none of these classes (no type descriptor, no
// name string: their RTTI and VTABLE entries are 0 there), and the cross build lays BSGeometry and NiNode out
// without flat's runtime data, so they are declared in the flat build only. Their fields are not mapped.
#if !defined(ENABLE_FALLOUT_VR)
namespace RE::NVFlex
{
	/**
	 * The instance buffer the debris owners of the engine keep.
	 */
	class __declspec(novtable) DebrisInstanceData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisInstanceData };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisInstanceData };

		// members
		std::byte unk10[0x20];  // 10
	};
	static_assert(sizeof(DebrisInstanceData) == 0x30);

	/**
	 * A BSGeometry that owns debris instances. It adds no fields: its constructor calls BSGeometry's and stores only
	 * its vtable.
	 */
	class __declspec(novtable) DebrisInstanceDataOwner :
		public BSGeometry  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisInstanceDataOwner };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisInstanceDataOwner };
		static constexpr auto Ni_RTTI{ Ni_RTTI::DebrisInstanceDataOwner };
	};
	static_assert(sizeof(DebrisInstanceDataOwner) == 0x160);

	/**
	 * The debris instances of one group, drawn as one geometry.
	 */
	class __declspec(novtable) DebrisInstanceGroup :
		public DebrisInstanceDataOwner  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisInstanceGroup };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisInstanceGroup };
		static constexpr auto Ni_RTTI{ Ni_RTTI::DebrisInstanceGroup };

		// members
		std::byte unk160[0x50];  // 160
	};
	static_assert(sizeof(DebrisInstanceGroup) == 0x1B0);

	/**
	 * One render pass of a debris group; its destructor releases the reference at 18.
	 */
	class __declspec(novtable) DebrisInstanceGroupPass :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisInstanceGroupPass };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisInstanceGroupPass };

		// members
		std::uint64_t unk10;  // 10
		void*         unk18;  // 18
	};
	static_assert(sizeof(DebrisInstanceGroupPass) == 0x20);

	template <class T>
	struct SingletonSDMOpShared
	{
	public:
		using value_type = T;
	};

	/**
	 * The debris instances of the game, a BSTSingletonSDM with NVFlex's own shared buffer.
	 */
	class __declspec(novtable) DebrisInstanceManager :
		public NiRefObject,                                                  // 00
		public BSTSingletonSDM<DebrisInstanceManager, SingletonSDMOpShared>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisInstanceManager };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisInstanceManager };

		// members
		std::byte unk18[0x38];  // 18
	};
	static_assert(sizeof(DebrisInstanceManager) == 0x50);

	/**
	 * A BSNiNode that holds debris instances.
	 */
	class __declspec(novtable) DebrisInstanceNode :
		public BSNiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisInstanceNode };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisInstanceNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::DebrisInstanceNode };

		// members
		std::byte unk140[0xB0];  // 140
	};
	static_assert(sizeof(DebrisInstanceNode) == 0x1F0);

	/**
	 * A BSNiNode of a piece of debris.
	 */
	class __declspec(novtable) DebrisNode :
		public BSNiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisNode };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::DebrisNode };

		// members
		std::byte unk140[0x10];  // 140
	};
	static_assert(sizeof(DebrisNode) == 0x150);

	/**
	 * The renderer of the debris instances.
	 */
	class __declspec(novtable) DebrisRenderer :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__DebrisRenderer };
		static constexpr auto VTABLE{ VTABLE::NVFlex__DebrisRenderer };

		// members
		std::byte unk10[0x38];  // 10
	};
	static_assert(sizeof(DebrisRenderer) == 0x48);

	/**
	 * The thread that steps the Flex solver.
	 */
	class __declspec(novtable) FlexThread :
		public BSThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NVFlex__FlexThread };
		static constexpr auto VTABLE{ VTABLE::NVFlex__FlexThread };

		// members
		std::byte unk50[0x18];  // 50
	};
	static_assert(sizeof(FlexThread) == 0x68);
}
#endif
