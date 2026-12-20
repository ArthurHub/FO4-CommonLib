#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	/**
	 * One subscription to a hkSignal. The signal deletes it through its own destructor, so a mod's slot may be from the
	 * mod's heap.
	 */
	class hkSlot
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSlot };
		static constexpr auto VTABLE{ VTABLE::hkSlot };

		explicit hkSlot(void* a_object) noexcept :
			object(a_object)
		{}

		virtual ~hkSlot() = default;  // 00

		// add
		virtual std::uint32_t MatchMethod(const void* a_method, std::int32_t a_methodSize) const = 0;  // 01 - 1 when the slot calls that function

		// members
		hkPtrAndInt<hkSlot, std::uint32_t, 3> next{};             // 08 - its low two bits are set once the slot is unsubscribed
		void*                                 object{ nullptr };  // 10 - nullptr for a plain function
	};
	static_assert(sizeof(hkSlot) == 0x18);

	/**
	 * One of Havok's events: the list of the slots subscribed to it. The low two bits are set while it fires.
	 *
	 * It has no lock of its own. Hold the world's write lock (hknpBSWorld::WriteLock) while you subscribe or unsubscribe
	 * from outside a physics step. The slots run on whichever thread fires the signal, often one of the physics'.
	 */
	class hkSignal
	{
	public:
		static constexpr std::uint64_t kFlags = 3;

		[[nodiscard]] bool HasSlots() const noexcept { return (slots.ptrAndInt & ~kFlags) != 0; }

		/**
		 * Puts a slot made with new in front of the others. The signal owns it from here on.
		 */
		void SubscribeSlot(hkSlot* a_slot) noexcept
		{
			a_slot->next.ptrAndInt = slots.ptrAndInt & ~kFlags;
			slots.ptrAndInt = reinterpret_cast<std::uint64_t>(a_slot) | (slots.ptrAndInt & kFlags);
		}

		/**
		 * Deletes the first slot of that object and function, or marks it to be deleted when the signal is firing.
		 * @return Whether there was one
		 */
		bool UnsubscribeInternal(void* a_object, const void* a_method, std::int32_t a_methodSize)
		{
			using func_t = hkBool* (*)(hkSignal*, hkBool*, void*, const void*, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(243301, 2257408) };  // VR: tested
			hkBool                         result;
			func(this, &result, a_object, a_method, a_methodSize);
			return result;
		}

		// members
		hkPtrAndInt<hkSlot, std::uint32_t, 3> slots;  // 00
	};
	static_assert(sizeof(hkSignal) == 0x8);

	/**
	 * A signal with the types of its arguments: what hkSignal0 to hkSignal5 have in common. The game's own slots are laid
	 * out the same, so both kinds can be in one list.
	 */
	template <class... Args>
	class hkSignalWithArgs :
		public hkSignal  // 00
	{
	public:
		using Function = void (*)(Args...);

		class Slot :
			public hkSlot  // 00
		{
		public:
			using hkSlot::hkSlot;

			// add
			virtual void Call(Args... a_args) = 0;  // 02
		};

		class GlobalSlot final :
			public Slot  // 00
		{
		public:
			explicit GlobalSlot(Function a_function) noexcept :
				Slot(nullptr), function(a_function)
			{}

			std::uint32_t MatchMethod(const void* a_method, std::int32_t a_methodSize) const override  // 01
			{
				return a_methodSize == sizeof(Function) && *static_cast<const Function*>(a_method) == function ? 1 : 0;
			}

			void Call(Args... a_args) override { function(a_args...); }  // 02

			// members
			Function function;  // 18
		};

		template <class T>
		class MemberSlot final :
			public Slot  // 00
		{
		public:
			using Method = void (T::*)(Args...);

			MemberSlot(T* a_object, Method a_method) noexcept :
				Slot(a_object), method(a_method)
			{}

			std::uint32_t MatchMethod(const void* a_method, std::int32_t a_methodSize) const override  // 01
			{
				return a_methodSize == sizeof(Method) && *static_cast<const Method*>(a_method) == method ? 1 : 0;
			}

			void Call(Args... a_args) override { (static_cast<T*>(this->object)->*method)(a_args...); }  // 02

			// members
			Method method;  // 18
		};

		void Subscribe(Function a_function) { SubscribeSlot(new GlobalSlot(a_function)); }

		template <class T>
		void Subscribe(T* a_object, void (T::*a_method)(Args...))
		{
			SubscribeSlot(new MemberSlot<T>(a_object, a_method));
		}

		/**
		 * @return Whether the function was subscribed
		 */
		bool Unsubscribe(Function a_function) { return UnsubscribeInternal(nullptr, &a_function, sizeof(a_function)); }

		template <class T>
		bool Unsubscribe(T* a_object, void (T::*a_method)(Args...))
		{
			return UnsubscribeInternal(a_object, &a_method, sizeof(a_method));
		}

		/**
		 * Calls every slot, as the engine's fire does: a slot that is unsubscribed meanwhile is deleted on the way.
		 */
		void Fire(Args... a_args)
		{
			slots.ptrAndInt = (slots.ptrAndInt & ~kFlags) | 1;
			auto* link = std::addressof(slots.ptrAndInt);
			auto* slot = reinterpret_cast<Slot*>(*link & ~kFlags);
			while (slot) {
				if ((slot->next.ptrAndInt & kFlags) == 0) {
					slot->Call(a_args...);
				}
				auto* following = reinterpret_cast<Slot*>(slot->next.ptrAndInt & ~kFlags);
				if ((slot->next.ptrAndInt & kFlags) != 0) {
					delete slot;
					*link = reinterpret_cast<std::uint64_t>(following) | (*link & kFlags);
				} else {
					link = std::addressof(slot->next.ptrAndInt);
				}
				slot = following;
			}
			slots.ptrAndInt &= ~kFlags;
		}
	};

	struct hkSignal0 :
		public hkSignalWithArgs<>  // 00
	{};

	template <class P0>
	struct hkSignal1 :
		public hkSignalWithArgs<P0>  // 00
	{};

	template <class P0, class P1>
	struct hkSignal2 :
		public hkSignalWithArgs<P0, P1>  // 00
	{};

	template <class P0, class P1, class P2>
	struct hkSignal3 :
		public hkSignalWithArgs<P0, P1, P2>  // 00
	{};

	template <class P0, class P1, class P2, class P3>
	struct hkSignal4 :
		public hkSignalWithArgs<P0, P1, P2, P3>  // 00
	{};

	template <class P0, class P1, class P2, class P3, class P4>
	struct hkSignal5 :
		public hkSignalWithArgs<P0, P1, P2, P3, P4>  // 00
	{};
	static_assert(sizeof(hkSignal2<void*, void*>) == 0x8);
	static_assert(sizeof(hkSignal2<void*, void*>::GlobalSlot) == 0x20);
}
