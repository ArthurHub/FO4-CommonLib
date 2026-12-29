#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSSynchronizedAnimationInstance :
		public BSTEventSink<BSTransformDeltaEvent>,  // 00
		public BSIntrusiveRefCounted                 // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSynchronizedAnimationInstance };
		static constexpr auto VTABLE{ VTABLE::BGSSynchronizedAnimationInstance };

		/**
		 * Whether a_ref is one of the characters of this synchronized animation (the handle is passed by address). With
		 * a_removeFromScene, a character found is also flagged to leave the animation and reverted.
		 */
		[[nodiscard]] bool ContainsCharacterRefr(const ObjectRefHandle& a_ref, bool a_removeFromScene)
		{
			using func_t = decltype(&BGSSynchronizedAnimationInstance::ContainsCharacterRefr);
			static REL::Relocation<func_t> func{ REL::RelocationID(1291193, 2214404) };  // VR: tested
			return func(this, a_ref, a_removeFromScene);
		}

		/**
		 * Adds a reference to the paired animation in a role. False when it can't take part.
		 */
		[[nodiscard]] bool AddCharacter(const ObjectRefHandle& a_ref, const BSFixedString& a_role)
		{
			using func_t = decltype(&BGSSynchronizedAnimationInstance::AddCharacter);
			static REL::Relocation<func_t> func{ REL::RelocationID(537664, 2214402) };  // VR: checked
			return func(this, a_ref, a_role);
		}

		// members
		std::uint8_t    unk0C[0x34];  // 0C
		BSReadWriteLock unk40;        // 40 - AddCharacter takes it for writing
		std::uint8_t    unk48[0x78];  // 48
	};
	static_assert(sizeof(BGSSynchronizedAnimationInstance) == 0xC0);
}
