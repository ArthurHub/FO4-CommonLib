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
	 * The upper half of a float.
	 */
	class hkHalf
	{
	public:
		[[nodiscard]] float         ToFloat() const noexcept { return std::bit_cast<float>(static_cast<std::uint32_t>(static_cast<std::uint16_t>(value)) << 16); }
		[[nodiscard]] static hkHalf FromFloat(float a_value) noexcept { return { static_cast<std::int16_t>(std::bit_cast<std::uint32_t>(a_value) >> 16) }; }

		// members
		std::int16_t value;  // 0
	};
	static_assert(sizeof(hkHalf) == 0x2);

	/**
	 * A positive float in one byte, in Havok's own code.
	 */
	class hkUFloat8
	{
	public:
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
