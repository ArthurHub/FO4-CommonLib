#pragma once

namespace RE
{
	class hkBool
	{
	public:
		hkBool() = default;
		hkBool(bool a_value) noexcept :
			b(a_value)
		{}
		hkBool(const hkBool&) = default;
		~hkBool() noexcept {}  // intentional

		hkBool& operator=(const hkBool&) = default;
		hkBool& operator=(bool a_value) noexcept
		{
			b = a_value;
			return *this;
		}

		[[nodiscard]] operator bool() const noexcept { return b; }
		[[nodiscard]] bool operator==(const hkBool& a_rhs) const noexcept { return b == a_rhs.b; }
		[[nodiscard]] bool operator==(bool a_rhs) const noexcept { return b == a_rhs; }

		// members
		bool b{ false };  // 0
	};
	static_assert(sizeof(hkBool) == 0x1);

	using hkBool32 = std::uint32_t;
	using hkBoolLL = std::uint64_t;

	/**
	 * The upper half of a float: 7 bits of mantissa, so steps of up to 1/128 of the value.
	 */
	class hkHalf
	{
	public:
		// The value cut toward zero, as the engine's plain assignment does it.
		[[nodiscard]] float         ToFloat() const noexcept { return std::bit_cast<float>(static_cast<std::uint32_t>(static_cast<std::uint16_t>(value)) << 16); }
		[[nodiscard]] static hkHalf FromFloat(float a_value) noexcept { return { static_cast<std::int16_t>(std::bit_cast<std::uint32_t>(a_value) >> 16) }; }

		// members
		std::int16_t value;  // 0
	};
	static_assert(sizeof(hkHalf) == 0x2);

	/**
	 * A positive float in one byte: an index in the engine's table of 256 values, 0.01 apart up to 0.07 and then about 7 %, up to
	 * 999936. 255 stands for "no limit" where the field is one.
	 */
	class hkUFloat8
	{
	public:
		/**
		 * Sets the table's first value that isn't below a_value, or its last one.
		 */
		void Set(const float& a_value)
		{
			using func_t = decltype(&hkUFloat8::Set);
			static REL::Relocation<func_t> func{ REL::RelocationID(882247, 2257406) };  // VR: checked
			func(this, a_value);
		}

		[[nodiscard]] float ToFloat() const
		{
			const auto encoded = GetEncodedFloat(value);
			return encoded ? std::bit_cast<float>((static_cast<std::uint32_t>(encoded) + 0x3B800) << 12) : 0.0F;
		}

		/**
		 * The table's entry: a float of 5 bits of exponent and 11 of mantissa.
		 */
		[[nodiscard]] static std::uint16_t GetEncodedFloat(std::uint8_t a_index)
		{
			using func_t = decltype(&hkUFloat8::GetEncodedFloat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1491162, 2258532) };  // VR: checked
			return func(a_index);
		}

		// members
		std::uint8_t value;  // 0
	};
	static_assert(sizeof(hkUFloat8) == 0x1);

	/**
	 * A pointer with a small number in its unused bits.
	 */
	template <class Pointer, class Integer, std::size_t Mask>
	class hkPtrAndInt
	{
	public:
		// members
		std::uint64_t ptrAndInt;  // 0
	};
	static_assert(sizeof(hkPtrAndInt<void, void, 0>) == 0x8);

	template <class E, class U>
	using hkEnum = REX::EnumSet<E, U>;

	template <class E, class U>
	using hkFlags = REX::EnumSet<E, U>;

	template <class T>
	class hkPadSpu
	{
	public:
		~hkPadSpu() noexcept {}  // NOLINT(modernize-use-equals-default)

		hkPadSpu& operator=(const T& a_value)
		{
			storage = a_value;
			return *this;
		}

		[[nodiscard]] T        val() const { return storage; }
		[[nodiscard]] T&       operator*() noexcept { return storage; }
		[[nodiscard]] const T& operator*() const noexcept { return storage; }
		[[nodiscard]] T*       operator->() noexcept { return std::addressof(storage); }
		[[nodiscard]] const T* operator->() const noexcept { return std::addressof(storage); }

		// members
		T storage;
	};

	enum class hkResultEnum
	{
		kSuccess,
		kFailure
	};

	struct hkResult
	{
	public:
		~hkResult() noexcept {}  // NOLINT(modernize-use-equals-default)

		hkResult& operator=(hkResultEnum a_value) noexcept
		{
			e = a_value;
			return *this;
		}

		[[nodiscard]] bool operator==(const hkResult& a_rhs) const noexcept { return e == a_rhs.e; }
		[[nodiscard]] bool operator==(hkResultEnum a_rhs) const noexcept { return e == a_rhs; }

		// members
		hkResultEnum e;  // 0
	};
	static_assert(sizeof(hkResult) == 0x4);
}
