#pragma once

namespace RE
{
	/**
	 * Havok's array inside an object of variable size: its elements lie at an offset from the array itself, so it can't be
	 * copied or moved.
	 */
	template <class T>
	class hkRelArray
	{
	public:
		using size_type = std::int32_t;
		using value_type = T;

		hkRelArray(const hkRelArray&) = delete;
		hkRelArray& operator=(const hkRelArray&) = delete;

		[[nodiscard]] T*        data() noexcept { return reinterpret_cast<T*>(reinterpret_cast<std::byte*>(this) + _offset); }
		[[nodiscard]] const T*  data() const noexcept { return reinterpret_cast<const T*>(reinterpret_cast<const std::byte*>(this) + _offset); }
		[[nodiscard]] size_type size() const noexcept { return _size; }
		[[nodiscard]] bool      empty() const noexcept { return _size == 0; }

		[[nodiscard]] T*       begin() noexcept { return data(); }
		[[nodiscard]] const T* begin() const noexcept { return data(); }
		[[nodiscard]] T*       end() noexcept { return data() + _size; }
		[[nodiscard]] const T* end() const noexcept { return data() + _size; }

		[[nodiscard]] T& operator[](size_type a_pos) noexcept
		{
			assert(a_pos >= 0 && a_pos < _size);
			return data()[a_pos];
		}

		[[nodiscard]] const T& operator[](size_type a_pos) const noexcept
		{
			assert(a_pos >= 0 && a_pos < _size);
			return data()[a_pos];
		}

		// members
		std::uint16_t _size;    // 00
		std::uint16_t _offset;  // 02 - from this array
	};
	static_assert(sizeof(hkRelArray<std::byte>) == 0x4);
}
