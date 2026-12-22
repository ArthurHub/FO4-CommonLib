#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	class Actor;

	/**
	 * Feeds one value of its owner into its graphs' variables each update (BSAnimationGraphManager::boundChannel).
	 * PollChannelUpdateImpl reads the value from the owner; the classes the engine makes are BSTAnimationGraphDataChannel's.
	 */
	class __declspec(novtable) BSAnimationGraphChannel :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAnimationGraphChannel };
		static constexpr auto VTABLE{ VTABLE::BSAnimationGraphChannel };

		virtual ~BSAnimationGraphChannel();  // 00

		// add
		virtual void PollChannelUpdateImpl(bool a_flag) = 0;  // 01
		virtual void Unk_02() = 0;                            // 02

		// members
		BSFixedString channelName;  // 10 - a fixed string per channel class, set by its constructor
	};
	static_assert(sizeof(BSAnimationGraphChannel) == 0x18);

	/**
	 * A channel that keeps its owner's value in value: PollChannelUpdateImpl asks the policy (such as
	 * ActorDirectionChannel<Actor, float>) for it. The vtable of each instance is in VTABLE_IDs.h, as
	 * VTABLE::BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_; its slot 1 is PollChannelUpdateImpl.
	 */
	template <class Owner, class Value, template <class, class> class Policy>
	class __declspec(novtable) BSTAnimationGraphDataChannel :
		public BSAnimationGraphChannel  // 00
	{
	public:
		~BSTAnimationGraphDataChannel() override;  // 00

		// override (BSAnimationGraphChannel)
		void PollChannelUpdateImpl(bool a_flag) override;  // 01
		void Unk_02() override;                            // 02

		// members
		Value                value;   // 18
		Policy<Owner, Value> policy;  // 20
		Owner*               owner;   // 28
	};

	/**
	 * The policy of the channel that feeds an actor's movement direction.
	 */
	template <class Owner, class Value>
	struct ActorDirectionChannel
	{
	public:
		// members
		std::uint32_t unk0{ 0 };  // 0
		std::uint8_t  unk4{ 0 };  // 4
	};
	static_assert(sizeof(ActorDirectionChannel<void, float>) == 0x8);

	/**
	 * The policy of the channel that feeds an actor's speed.
	 */
	template <class Owner, class Value>
	struct ActorSpeedChannel
	{
	public:
		// members
		std::uint32_t unk0{ 0 };     // 0
		float         unk4{ 1.0F };  // 4
	};
	static_assert(sizeof(ActorSpeedChannel<void, float>) == 0x8);
	static_assert(sizeof(BSTAnimationGraphDataChannel<Actor, float, ActorDirectionChannel>) == 0x30);
	static_assert(sizeof(BSTAnimationGraphDataChannel<Actor, float, ActorSpeedChannel>) == 0x30);
}
