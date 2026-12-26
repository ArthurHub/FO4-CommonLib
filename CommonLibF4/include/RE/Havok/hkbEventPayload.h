#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkbEventPayload;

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
	 * A hkbEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbCameraShakeEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCameraShakeEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbCameraShakeEventPayload };

		// members
		float amplitude;  // 10 - default 1
		float halfLife;   // 14 - default 1
	};
	static_assert(sizeof(hkbCameraShakeEventPayload) == 0x18);

	/**
	 * A hkbEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbEventPayloadList :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventPayloadList };
		static constexpr auto VTABLE{ VTABLE::hkbEventPayloadList };

		// members
		hkArray<hkbEventPayload*> payloads;  // 10
	};
	static_assert(sizeof(hkbEventPayloadList) == 0x20);

	/**
	 * A hkbEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbIntEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbIntEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbIntEventPayload };

		// members
		std::int32_t data;  // 10
	};
	static_assert(sizeof(hkbIntEventPayload) == 0x18);

	/**
	 * A hkbEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbNamedEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedEventPayload };

		// members
		hkStringPtr name;  // 10
	};
	static_assert(sizeof(hkbNamedEventPayload) == 0x18);

	/**
	 * A hkbNamedEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbNamedIntEventPayload :
		public hkbNamedEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedIntEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedIntEventPayload };

		// members
		std::int32_t data;  // 18
	};
	static_assert(sizeof(hkbNamedIntEventPayload) == 0x20);

	/**
	 * A hkbNamedEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbNamedRealEventPayload :
		public hkbNamedEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedRealEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedRealEventPayload };

		// members
		float data;  // 18
	};
	static_assert(sizeof(hkbNamedRealEventPayload) == 0x20);

	/**
	 * A hkbNamedEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbNamedStringEventPayload :
		public hkbNamedEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNamedStringEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbNamedStringEventPayload };

		// members
		hkStringPtr data;  // 18
	};
	static_assert(sizeof(hkbNamedStringEventPayload) == 0x20);

	/**
	 * A hkbEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbParticleSystemEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbParticleSystemEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbParticleSystemEventPayload };

		enum class SystemType : std::uint8_t
		{
			kDebris = 0,
			kDust = 1,
			kExplosion = 2,
			kSmoke = 3,
			kSparks = 4
		};

		// members
		hkEnum<SystemType, std::uint8_t> type;           // 10
		std::int16_t                     emitBoneIndex;  // 12 - default -1
		hkVector4f                       offset;         // 20
		hkVector4f                       direction;      // 30 - default 0, 0, 1, 0
		std::int32_t                     numParticles;   // 40 - default 100
		float                            speed;          // 44 - default 1
	};
	static_assert(sizeof(hkbParticleSystemEventPayload) == 0x50);

	/**
	 * A hkbEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbRealEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRealEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbRealEventPayload };

		// members
		float data;  // 10
	};
	static_assert(sizeof(hkbRealEventPayload) == 0x18);

	/**
	 * A hkbEventPayload of the engine's.
	 */
	class __declspec(novtable) hkbStringEventPayload :
		public hkbEventPayload  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStringEventPayload };
		static constexpr auto VTABLE{ VTABLE::hkbStringEventPayload };

		// members
		hkStringPtr data;  // 10
	};
	static_assert(sizeof(hkbStringEventPayload) == 0x18);
}
