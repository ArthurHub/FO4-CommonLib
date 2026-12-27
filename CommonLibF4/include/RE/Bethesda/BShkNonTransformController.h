#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BShkNonTransformController
	{
	public:
		static constexpr auto RTTI{ RTTI::BShkNonTransformController };
		static constexpr auto VTABLE{ VTABLE::BShkNonTransformController };

		// add
		virtual void Unk_00();                                              // 00
		virtual void Init();                                                // 01 - PDB: BShkNonTransformController::Init(BShkNonTransformController::ConstructionInfo&)
		virtual void Sync();                                                // 02 - PDB: BGShkPhonemeController::Sync(hkbGeneratorOutput&)
		virtual bool FindTarget(const char* a_name, NiAVObject* a_object);  // 03

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BShkNonTransformController) == 0x18);

	/**
	 * A BShkNonTransformController of the engine's. It adds no fields to BShkNonTransformController.
	 */
	class __declspec(novtable) BShkFloatController :
		public BShkNonTransformController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BShkFloatController };
		static constexpr auto VTABLE{ VTABLE::BShkFloatController };
	};
	static_assert(sizeof(BShkFloatController) == 0x18);

	/**
	 * A BShkFloatController of the engine's.
	 */
	class __declspec(novtable) BGShkMatFadeController :
		public BShkFloatController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGShkMatFadeController };
		static constexpr auto VTABLE{ VTABLE::BGShkMatFadeController };

		// members
		float lastFade;  // 18
	};
	static_assert(sizeof(BGShkMatFadeController) == 0x20);

	/**
	 * A BShkFloatController of the engine's.
	 */
	class __declspec(novtable) BGShkPhonemeController :
		public BShkFloatController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGShkPhonemeController };
		static constexpr auto VTABLE{ VTABLE::BGShkPhonemeController };

		// members
		BSFixedString targetName;   // 18
		std::uint16_t target;       // 20 - the index of the face morph it drives
		std::int16_t  targetState;  // 22 - 1: look the target up by name; -1: found
	};
	static_assert(sizeof(BGShkPhonemeController) == 0x28);

	/**
	 * A BShkFloatController of the engine's. It adds no fields to BShkFloatController.
	 */
	class __declspec(novtable) BShkVisibilityController :
		public BShkFloatController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BShkVisibilityController };
		static constexpr auto VTABLE{ VTABLE::BShkVisibilityController };
	};
	static_assert(sizeof(BShkVisibilityController) == 0x18);
}
