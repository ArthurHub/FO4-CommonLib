#pragma once

#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiNode.h"

namespace RE
{
	class NiObject;

	// A node that turns to the camera it is drawn for.
	class __declspec(novtable) NiBillboardNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBillboardNode };
		static constexpr auto VTABLE{ VTABLE::NiBillboardNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBillboardNode };

		enum class FaceMode
		{
			kAlwaysFaceCamera = 0x0,
			kRotateAboutUp = 0x1,
			kRigidFaceCamera = 0x2,
			kAlwaysFaceCenter = 0x3,
			kRigidFaceCenter = 0x4,
			kBSRotateAboutUp = 0x5
		};

		[[nodiscard]] NiTFlags<std::uint16_t, NiBillboardNode>& GetBillboardFlags() noexcept
		{
			return REL::RelocateMember<NiTFlags<std::uint16_t, NiBillboardNode>>(this, 0x140, 0x180);
		}

		[[nodiscard]] const NiTFlags<std::uint16_t, NiBillboardNode>& GetBillboardFlags() const noexcept
		{
			return REL::RelocateMember<const NiTFlags<std::uint16_t, NiBillboardNode>>(this, 0x140, 0x180);
		}

		/**
		 * Makes an empty node: the factory a mesh file's loader calls.
		 */
		[[nodiscard]] static NiObject* CreateObject()
		{
			using func_t = decltype(&NiBillboardNode::CreateObject);
			static REL::Relocation<func_t> func{ REL::VariantID(616101, 2270556, 0x1C38220) };  // VR: checked
			return func();
		}

		// members
		NiTFlags<std::uint16_t, NiBillboardNode> flags;   // 140, VR 180
		std::uint64_t                            pad148;  // 148, VR 188
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiBillboardNode) == 0x190);
#else
	static_assert(sizeof(NiBillboardNode) == 0x150);
#endif
}
