#pragma once

#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiProperty.h"

namespace RE
{
	class __declspec(novtable) NiAlphaProperty :
		public NiProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAlphaProperty };
		static constexpr auto VTABLE{ VTABLE::NiAlphaProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiAlphaProperty };

		enum class AlphaFunction
		{
			kOne,
			kZero,
			kSrcColor,
			kInvSrcColor,
			kDestColor,
			kInvDestColor,
			kSrcAlpha,
			kInvSrcAlpha,
			kDestAlpha,
			kInvDestAlpha,
			kSrcAlphaTest
		};

		enum class TestFunction
		{
			kAlways,
			kLess,
			kEqual,
			kLessEqual,
			kGreater,
			kNotEqual,
			kGreaterEqual,
			kNever
		};

		NiAlphaProperty()
		{
			stl::emplace_vtable(this);
			NiTFlags<std::uint16_t, NiProperty> f;
			f.flags = 0xEC;
			flags = f;
			alphaTestRef = 0;
		}
		virtual ~NiAlphaProperty();

		F4_HEAP_REDEFINE_ALIGNED_NEW(NiAlphaProperty);

		/**
		 * Sets the destination blend function, bits 5-8 of flags. Written here, as the game's own setter is (1.10.163
		 * 725249): 1.10.984 and 1.11.x inline it and have no function to call.
		 */
		void SetDestBlendMode(AlphaFunction f)
		{
			flags.flags = static_cast<std::uint16_t>((flags.flags & 0xFE1F) | (static_cast<std::uint16_t>(f) << 5));
		}

		/**
		 * Sets the source blend function, bits 1-4 of flags (the game's 1.10.163 976961, inlined on later runtimes).
		 */
		void SetSrcBlendMode(AlphaFunction f)
		{
			flags.flags = static_cast<std::uint16_t>((flags.flags & 0xFFE1) | (static_cast<std::uint16_t>(f) << 1));
		}

		/**
		 * Sets the alpha test function, bits 10-12 of flags (the game's setter next to 976961, inlined on later runtimes).
		 */
		void SetTestMode(TestFunction f)
		{
			flags.flags = static_cast<std::uint16_t>((flags.flags & 0xE3FF) | (static_cast<std::uint16_t>(f) << 10));
		}

		/**
		 * Makes an alpha property as the game does: keep it in a NiPointer.
		 */
		[[nodiscard]] static NiAlphaProperty* Create()
		{
			auto* property = static_cast<NiAlphaProperty*>(aligned_alloc(0x10, sizeof(NiAlphaProperty)));
			return property ? property->ctor() : nullptr;
		}

		/**
		 * Turns alpha blending, bit 0 of flags, on or off (the game's 1.10.163 645586, inlined on later runtimes).
		 */
		void SetAlphaBlending(bool b)
		{
			flags.flags = static_cast<std::uint16_t>(b ? flags.flags | 0x0001 : flags.flags & 0xFFFE);
		}

		/**
		 * Turns alpha testing, bit 9 of flags, on or off (the game's setter next to 645586, inlined on later runtimes).
		 */
		void SetAlphaTesting(bool b)
		{
			flags.flags = static_cast<std::uint16_t>(b ? flags.flags | 0x0200 : flags.flags & 0xFDFF);
		}

	private:
		NiAlphaProperty* ctor()
		{
			using func_t = decltype(&NiAlphaProperty::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1487963, 2316365) };  // VR: tested
			return func(this);
		}

	public:
		// members
		NiTFlags<std::uint16_t, NiProperty> flags;         // 28
		std::int8_t                         alphaTestRef;  // 2A
	};
	static_assert(sizeof(NiAlphaProperty) == 0x30);
}
