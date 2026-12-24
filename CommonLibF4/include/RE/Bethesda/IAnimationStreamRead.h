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
	class __declspec(novtable) IAnimationStreamRead
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationStreamRead };
		static constexpr auto VTABLE{ VTABLE::IAnimationStreamRead };

		// add
		virtual ~IAnimationStreamRead();                                  // 00
		virtual void Unk_01();                                            // 01
		virtual bool ReadImpl(BSFixedString& a_fixedString);              // 0F
		virtual bool ReadImpl(std::uint64_t& a_number);                   // 0E
		virtual bool ReadImpl(std::uint32_t& a_number);                   // 0D
		virtual bool ReadImpl(std::int32_t& a_number);                    // 0C
		virtual bool ReadImpl(std::uint16_t& a_number);                   // 0B
		virtual bool ReadImpl(std::int16_t& a_number);                    // 0A
		virtual bool ReadImpl(std::uint8_t& a_byte);                      // 09
		virtual bool ReadImpl(bool& a_flag);                              // 08
		virtual bool ReadImpl(float& a_value);                            // 07
		virtual bool ReadImpl(BSResource::ID& a_id);                      // 06
		virtual bool ReadImpl(hkVector4f& a_vector4f);                    // 05
		virtual bool ReadImpl(hkQuaternionf& a_quaternionf);              // 04
		virtual bool ReadImpl(hkQsTransformf& a_transform);               // 03
		virtual bool ReadImpl(SubgraphIdentifier& a_subgraphIdentifier);  // 02
	};
	static_assert(sizeof(IAnimationStreamRead) == 0x8);

	/**
	 * A IAnimationStreamRead of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationStreamLoadGame :
		public IAnimationStreamRead  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationStreamLoadGame };
		static constexpr auto VTABLE{ VTABLE::AnimationStreamLoadGame };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(AnimationStreamLoadGame) == 0x10);
}
