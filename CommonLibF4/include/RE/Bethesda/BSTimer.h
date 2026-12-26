#pragma once

namespace RE
{
	class BSTimer
	{
	public:
		[[nodiscard]] static BSTimer* GetSingleton()
		{
			static REL::Relocation<BSTimer*> singleton{ REL::RelocationID(1256126, 2703179) };
			return singleton.get();
		}

		[[nodiscard]] static float QGlobalTimeMultiplier()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(365546, 2666307) };
			return *value;
		}

		[[nodiscard]] static float QGlobalTimeMultiplierTarget()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(1266509, 2666308) };
			return *value;
		}

		void SetGlobalTimeMultiplier(float a_mult, bool a_now)
		{
			using func_t = decltype(&BSTimer::SetGlobalTimeMultiplier);
			static REL::Relocation<func_t> func{ REL::RelocationID(1419977, 2267970) };
			return func(this, a_mult, a_now);
		}

		/**
		 * Moves the global time multiplier one step toward its target: by 2% of itself, at least 0.02, never past it.
		 */
		static void UpdateGlobalTimeMultiplier()
		{
			using func_t = decltype(&BSTimer::UpdateGlobalTimeMultiplier);
			static REL::Relocation<func_t> func{ REL::RelocationID(183659, 2267971) };  // VR: tested
			return func();
		}

		/**
		 * A member on the running game, as GetMember(&BSTimer::firstTime). 1.11.x has a member more ahead of lastTime and
		 * one behind it, so from lastTime on a member read directly is 1.10.x's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T BSTimer::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T BSTimer::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		/**
		 * Stops the clock: the time until the matching Enable doesn't count. Counted.
		 */
		void Disable()
		{
			using func_t = decltype(&BSTimer::Disable);
			static REL::Relocation<func_t> func{ REL::RelocationID(262971, 2267973) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes one Disable back; with the last one the clock goes on from where it stopped.
		 */
		void Enable()
		{
			using func_t = decltype(&BSTimer::Enable);
			static REL::Relocation<func_t> func{ REL::RelocationID(1233803, 2267972) };  // VR: checked
			return func(this);
		}

		// members, at 1.10.x's and VR's offsets
		std::int64_t  highPrecisionInitTime;          // 00
		float         clamp;                          // 08
		float         clampRemainder;                 // 0C
		float         delta;                          // 10
		float         realTimeDelta;                  // 14
		std::uint64_t lastTime;                       // 18
		std::uint64_t firstTime;                      // 20
		std::uint64_t disabledLastTime;               // 28
		std::uint64_t disabledFirstTime;              // 30
		std::uint32_t disableCounter;                 // 38
		bool          useGlobalTimeMultiplierTarget;  // 3C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			if (!REL::Module::IsAE() || offset < 0x18) {
				return offset;
			}
			return offset + (offset == 0x18 ? 0x08 : 0x10);
		}
	};
	static_assert(sizeof(BSTimer) == 0x40);

	// Counts down to endTime, both in the performance counter's ticks: how long a HUD notification stays.
	struct CountdownTimer
	{
	public:
		// members
		std::uint64_t startTime;  // 00
		std::uint64_t endTime;    // 08
		bool          isActive;   // 10
	};
	static_assert(sizeof(CountdownTimer) == 0x18);

	/**
	* The engine's precision timer: QueryPerformanceCounter ticks.
	*/
	class BSPrecisionTimer
	{
	public:
		/**
		* The performance counter now.
		*/
		[[nodiscard]] static std::uint64_t GetTimer()
		{
			using func_t = decltype(&BSPrecisionTimer::GetTimer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1300983, 2267999) };  // VR: tested
			return func();
		}

		/**
		* The performance counter's ticks per millisecond.
		*/
		[[nodiscard]] static float GetFrequencyMS()
		{
			static REL::Relocation<float*> frequency{ REL::RelocationID(711608, 2666309) };  // VR: tested
			return *frequency;
		}
	};
}
