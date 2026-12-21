#pragma once

#include "RE/NetImmerse/NiExtraData.h"
#include "RE/NetImmerse/NiObjectNET.h"

namespace RE
{
	// The extra data "BSX" on a model's root: what the model needs of the engine.
	class __declspec(novtable) BSXFlags :
		public NiIntegerExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSXFlags };
		static constexpr auto VTABLE{ VTABLE::BSXFlags };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSXFlags };

		enum class Flag : std::int32_t
		{
			kNone = 0,
			kAnimated = 1 << 0,
			kHavok = 1 << 1,
			kRagdoll = 1 << 2,
			kComplex = 1 << 3,
			kAddon = 1 << 4,
			kEditorMarker = 1 << 5,
			kDynamic = 1 << 6,
			kArticulated = 1 << 7,
			kNeedsTransformUpdate = 1 << 8,
			kExternalEmit = 1 << 9,
			kMagicShaderParticles = 1 << 10,
			kLights = 1 << 11,
			kBreakable = 1 << 12,
			kSearchedBreakable = 1 << 13
		};

		explicit BSXFlags(REX::EnumSet<Flag, std::int32_t> a_value = Flag::kNone) :
			NiIntegerExtraData("BSX", a_value.underlying())
		{
			stl::emplace_vtable(this);
		}

		[[nodiscard]] REX::EnumSet<Flag, std::int32_t> GetFlags() const noexcept { return static_cast<Flag>(value); }
		void                                           SetFlags(REX::EnumSet<Flag, std::int32_t> a_value) noexcept { value = a_value.underlying(); }

		// The flags of a_object itself, null without.
		[[nodiscard]] static BSXFlags* Find(const NiObjectNET* a_object) noexcept
		{
			return a_object ? static_cast<BSXFlags*>(a_object->GetExtraData("BSX")) : nullptr;
		}
	};
	static_assert(sizeof(BSXFlags) == 0x20);
}
