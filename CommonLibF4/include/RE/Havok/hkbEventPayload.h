#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbEventPayload :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbEventPayload };
	};
	static_assert(sizeof(hkbEventPayload) == 0x10);

	/**
	 * A hkbEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCameraShakeEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCameraShakeEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbCameraShakeEventPayload };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbCameraShakeEventPayload) == 0x18);

	/**
	 * A hkbEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEventPayloadList :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventPayloadList };
		static constexpr auto VTABLE{ VTABLE::hkbEventPayloadList };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbEventPayloadList) == 0x20);

	/**
	 * A hkbEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbIntEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbIntEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbIntEventPayload };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbIntEventPayload) == 0x18);

	/**
	 * A hkbEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbNamedEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedEventPayload };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbNamedEventPayload) == 0x18);

	/**
	 * A hkbNamedEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbNamedIntEventPayload :
		public hkbNamedEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedIntEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedIntEventPayload };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(hkbNamedIntEventPayload) == 0x20);

	/**
	 * A hkbNamedEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbNamedRealEventPayload :
		public hkbNamedEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedRealEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedRealEventPayload };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(hkbNamedRealEventPayload) == 0x20);

	/**
	 * A hkbNamedEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbNamedStringEventPayload :
		public hkbNamedEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedStringEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedStringEventPayload };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(hkbNamedStringEventPayload) == 0x20);

	/**
	 * A hkbEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbParticleSystemEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbParticleSystemEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbParticleSystemEventPayload };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkbParticleSystemEventPayload) == 0x50);

	/**
	 * A hkbEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbRealEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRealEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbRealEventPayload };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbRealEventPayload) == 0x18);

	/**
	 * A hkbEventPayload of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStringEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStringEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbStringEventPayload };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbStringEventPayload) == 0x18);
}
