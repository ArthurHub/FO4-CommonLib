#pragma once

#include "RE/Bethesda/BSInputEventSingleUser.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class __declspec(novtable) MenuCursor :
		public BSInputEventSingleUser,      // 00
		public BSTSingletonSDM<MenuCursor>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MenuCursor };
		static constexpr auto VTABLE{ VTABLE::MenuCursor };

		[[nodiscard]] static MenuCursor* GetSingleton()
		{
			static REL::Relocation<MenuCursor**> singleton{ REL::RelocationID(695696, 2696546, 695696, 4803837) };
			return *singleton;
		}

		void CenterCursor()
		{
			using func_t = decltype(&MenuCursor::CenterCursor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1107298, 2287473) };
			return func(this);
		}

		void ClearConstraints() noexcept
		{
			leftConstraintPct = 0.0f;
			rightConstraintPct = 0.0f;
			topConstraintPct = 0.0f;
			bottomConstraintPct = 0.0f;
		}

		void ConstrainForPipboy();
		void ConstrainForPipboyPA();

		/**
		 * Counts one more user of the cursor (registeredCursors) and tells the cursors where it is.
		 */
		void RegisterCursor()
		{
			using func_t = decltype(&MenuCursor::RegisterCursor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1318193, 2287485) };  // VR: tested
			return func(this);
		}

		void SetCursorConstraintsRaw(std::uint32_t a_tlx, std::uint32_t a_tly, std::uint32_t a_width, std::uint32_t a_height)
		{
			using func_t = decltype(&MenuCursor::SetCursorConstraintsRaw);
			static REL::Relocation<func_t> func{ REL::VariantID(907092, 2287480, 0x219DEA0) };
			return func(this, a_tlx, a_tly, a_width, a_height);
		}

		// places the cursor, in the screen's pixels within its constraints, and tells the registered cursors where it is
		void SetCursorPos(std::int32_t a_x, std::int32_t a_y)
		{
			using func_t = decltype(&MenuCursor::SetCursorPos);
			static REL::Relocation<func_t> func{ REL::RelocationID(865628, 2287488) };  // VR: checked
			return func(this, a_x, a_y);
		}

		/**
		 * Counts one user of the cursor fewer (registeredCursors); the last one hides it.
		 */
		void UnregisterCursor()
		{
			using func_t = decltype(&MenuCursor::UnregisterCursor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1225249, 2287486) };  // VR: tested
			return func(this);
		}

		// members
		std::int32_t  cursorPosX;                  // 24
		std::int32_t  cursorPosY;                  // 28
		std::int32_t  minCursorX;                  // 2C
		std::int32_t  minCursorY;                  // 30
		std::int32_t  maxCursorX;                  // 34
		std::int32_t  maxCursorY;                  // 38
		float         leftConstraintPct;           // 3C
		float         rightConstraintPct;          // 40
		float         topConstraintPct;            // 44
		float         bottomConstraintPct;         // 48
		float         gamepadCursorSpeed;          // 4C
		std::uint32_t registeredCursors;           // 50
		bool          forceOSCursorPos;            // 54
		bool          allowGamepadCursorOverride;  // 55
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// a wand's touchpad moves the cursor by how far the finger is from where its touch began
		bool         resetTouchpadOrigin;  // VR 56 - the next position event is taken as the touch's beginning
		float        touchpadOriginX;      // VR 58
		float        touchpadOriginY;      // VR 5C
		std::int32_t cursorPosXAtOrigin;   // VR 60
		std::int32_t cursorPosYAtOrigin;   // VR 64
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MenuCursor) == 0x68);
#else
	static_assert(sizeof(MenuCursor) == 0x58);
#endif
}
