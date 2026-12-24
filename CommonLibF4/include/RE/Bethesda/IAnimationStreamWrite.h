#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	class hkQsTransformf;
	class hkQuaternionf;
	class hkVector4f;
	struct SubgraphIdentifier;

	namespace BSResource
	{
		struct ID;
	}

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IAnimationStreamWrite
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationStreamWrite };
		static constexpr auto VTABLE{ VTABLE::IAnimationStreamWrite };

		// add
		virtual ~IAnimationStreamWrite();                                  // 00
		virtual bool WriteImpl(char*& a_name);                             // 0E
		virtual bool WriteImpl(std::uint64_t& a_number);                   // 0D
		virtual bool WriteImpl(std::uint32_t& a_number);                   // 0C
		virtual bool WriteImpl(std::int32_t& a_number);                    // 0B
		virtual bool WriteImpl(std::uint16_t& a_number);                   // 0A
		virtual bool WriteImpl(std::int16_t& a_number);                    // 09
		virtual bool WriteImpl(std::uint8_t& a_byte);                      // 08
		virtual bool WriteImpl(bool& a_flag);                              // 07
		virtual bool WriteImpl(float& a_value);                            // 06
		virtual bool WriteImpl(BSResource::ID& a_id);                      // 05
		virtual bool WriteImpl(hkVector4f& a_vector4f);                    // 04
		virtual bool WriteImpl(hkQuaternionf& a_quaternionf);              // 03
		virtual bool WriteImpl(hkQsTransformf& a_transform);               // 02
		virtual bool WriteImpl(SubgraphIdentifier& a_subgraphIdentifier);  // 01
	};
	static_assert(sizeof(IAnimationStreamWrite) == 0x8);

	/**
	 * A IAnimationStreamWrite of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationStreamSaveGame :
		public IAnimationStreamWrite  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationStreamSaveGame };
		static constexpr auto VTABLE{ VTABLE::AnimationStreamSaveGame };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(AnimationStreamSaveGame) == 0x10);
}
