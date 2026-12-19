#include <catch2/catch_test_macros.hpp>

#include "RE/Fallout.h"

namespace
{
	/**
	 * Takes every event type and keeps the type of the handler that was called last.
	 */
	class Recorder final : public RE::BSInputEventUser
	{
	public:
		void OnKinectEvent(const RE::KinectEvent*) override { called = RE::KinectEvent::TYPE; }
		void OnDeviceConnectEvent(const RE::DeviceConnectEvent*) override { called = RE::DeviceConnectEvent::TYPE; }
		void OnThumbstickEvent(const RE::ThumbstickEvent*) override { called = RE::ThumbstickEvent::TYPE; }
		void OnCursorMoveEvent(const RE::CursorMoveEvent*) override { called = RE::CursorMoveEvent::TYPE; }
		void OnMouseMoveEvent(const RE::MouseMoveEvent*) override { called = RE::MouseMoveEvent::TYPE; }
		void OnCharacterEvent(const RE::CharacterEvent*) override { called = RE::CharacterEvent::TYPE; }
		void OnButtonEvent(const RE::ButtonEvent*) override { called = RE::ButtonEvent::TYPE; }
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		void OnVrWandTouchpadPositionEvent(const RE::VrWandTouchpadPositionEvent*) override
		{
			called = RE::VrWandTouchpadPositionEvent::TYPE;
		}
		void OnVrWandTouchpadSwipeEvent(const RE::VrWandTouchpadSwipeEvent*) override { called = RE::VrWandTouchpadSwipeEvent::TYPE; }
		void OnVrWandTriggerAnalogEvent(const RE::VrWandTriggerAnalogEvent*) override { called = RE::VrWandTriggerAnalogEvent::TYPE; }
#endif

		RE::INPUT_EVENT_TYPE called{ RE::INPUT_EVENT_TYPE::kNone };
	};
}

TEST_CASE("BSInputEventUser: each event type's handler is in the slot the game calls for it", "[RE][Input]")
{
	// the vtable slot BSInputEventUser::HandleInputEvent calls for each value of INPUT_EVENT_TYPE, from the exes
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	constexpr std::array slots{ 0xB, 0x9, 0x8, 0xA, 0x7, 0x6, 0x5, 0x4, 0x3, 0x2 };
#else
	constexpr std::array slots{ 0x8, 0x6, 0x5, 0x7, 0x4, 0x3, 0x2 };
#endif
	STATIC_REQUIRE(slots.size() == static_cast<std::size_t>(std::to_underlying(RE::INPUT_EVENT_TYPE::kNone)));

	Recorder recorder;
	using handler_t = void (*)(RE::BSInputEventUser*, const RE::InputEvent*);
	const auto* vtable = *reinterpret_cast<const handler_t* const*>(&recorder);
	for (std::size_t type = 0; type < slots.size(); ++type) {
		recorder.called = RE::INPUT_EVENT_TYPE::kNone;
		vtable[slots[type]](&recorder, nullptr);
		CHECK(std::to_underlying(recorder.called) == static_cast<std::int32_t>(type));
	}
}
