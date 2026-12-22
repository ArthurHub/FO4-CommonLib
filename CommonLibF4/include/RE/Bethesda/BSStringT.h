#pragma once

namespace RE
{
	template <class CharT, std::uint16_t>
	class DynamicMemoryManagementPol
	{
	public:
		using value_type = CharT;
		using size_type = std::uint16_t;
		using propagate_on_container_move_assignment = std::true_type;

		[[nodiscard]] value_type* allocate(size_type a_count) { return calloc<value_type>(a_count); }

		void deallocate(value_type* a_ptr, size_type) { free(a_ptr); }
	};

	template <class CharT, std::uint16_t N>
	class FixedLengthMemoryManagementPol
	{
	public:
		using value_type = CharT;
		using size_type = std::uint16_t;
		using propagate_on_container_move_assignment = std::false_type;

		[[nodiscard]] value_type* allocate(size_type a_count)
		{
			if (a_count <= N) {
				return _buffer;
			} else {
				stl::report_and_fail("failed to satisfy allocation request"sv);
			}
		}

		void deallocate(value_type* a_ptr, size_type a_count)
		{
			assert(a_ptr == _buffer);
			assert(a_count <= N);
		}

	private:
		value_type _buffer[N]{ static_cast<value_type>(0) };
	};

	template <
		class CharT,
		std::uint16_t N = static_cast<std::uint16_t>(-1),
		template <class, std::uint16_t> class Allocator = DynamicMemoryManagementPol>
	class BSStringT :
		public Allocator<CharT, N>  // 00
	{
	public:
		using value_type = CharT;
		using pointer = value_type*;
		using const_pointer = const value_type*;
		using reference = value_type&;
		using const_reference = const value_type&;
		using size_type = std::uint16_t;
		using allocator_type = Allocator<value_type, N>;
		using traits_type = std::char_traits<value_type>;

		constexpr BSStringT() noexcept = default;

		BSStringT(const BSStringT& a_rhs) { copy_from(a_rhs); }

		BSStringT(BSStringT&& a_rhs) noexcept
		{
			if constexpr (allocator_type::propagate_on_container_move_assignment::value) {
				move_from(std::move(a_rhs));
			} else {
				copy_from(a_rhs);
			}
		}

		~BSStringT() { release(); }

		BSStringT& operator=(const BSStringT& a_rhs)
		{
			if (this != std::addressof(a_rhs)) {
				copy_from(a_rhs);
			}
			return *this;
		}

		BSStringT& operator=(BSStringT&& a_rhs) noexcept
		{
			if (this != std::addressof(a_rhs)) {
				if constexpr (allocator_type::propagate_on_container_move_assignment::value) {
					move_from(std::move(a_rhs));
				} else {
					copy_from(a_rhs);
				}
			}
			return *this;
		}

		/**
		 * Copies apString in (at most auiMaxLen characters; 0 for all of it), growing the heap buffer as needed. The engine's
		 * is BSString's alone (data at +0, capacity at +0xA, grown by DynamicMemoryManagementPol), so a BSStaticStringT has none.
		 */
		bool Set(const char* apString, std::uint64_t auiMaxLen)
			requires(std::is_same_v<CharT, char> && std::is_same_v<allocator_type, DynamicMemoryManagementPol<CharT, N>>)
		{
			using func_t = decltype(&BSStringT::Set);
			static REL::Relocation<func_t> func{ REL::RelocationID(407804, 2189084, 407804, 4471693) };  // VR: tested
			return func(this, apString, auiMaxLen);
		}

		/**
		 * Formats like printf into the string and returns what vsprintf_s gave (the length, or -1). The engine formats
		 * into a 4096-character buffer and cuts a longer a_format in place, so a_format must be writable past that.
		 * Only BSString (BSStringT<char>) and BSStaticStringT<260> have it.
		 */
		template <class... Args>
		int SPrintF(const char* a_format, Args... a_args)
		{
			using func_t = int (*)(BSStringT*, const char*, ...);
			if constexpr (std::is_same_v<allocator_type, FixedLengthMemoryManagementPol<char, 260>>) {
				static REL::Relocation<func_t> func{ REL::RelocationID(1374015, 2189113, 1374015, 4476147) };  // VR: tested
				return func(this, a_format, a_args...);
			} else {
				static_assert(std::is_same_v<allocator_type, DynamicMemoryManagementPol<char, static_cast<std::uint16_t>(-1)>>,
					"the engine has SPrintF only for BSStringT<char> and BSStaticStringT<260>");
				static REL::Relocation<func_t> func{ REL::RelocationID(1368501, 2189620, 1368501, 4472894) };  // VR: tested
				return func(this, a_format, a_args...);
			}
		}

		[[nodiscard]] const_pointer data() const noexcept { return _data; }
		[[nodiscard]] pointer       data() noexcept { return _data; }

		[[nodiscard]] const_pointer c_str() const noexcept { return data(); }

		[[nodiscard]] operator std::basic_string_view<value_type, traits_type>() const noexcept { return { data(), size() }; }

		[[nodiscard]] bool empty() const noexcept { return size() == 0; }

		[[nodiscard]] size_type size() const noexcept { return length(); }
		[[nodiscard]] size_type length() const noexcept { return _size == N ? static_cast<size_type>(traits_type::length(c_str())) : _size; }

		[[nodiscard]] size_type capacity() const noexcept { return _capacity; }

	private:
		void release()
		{
			allocator_type::deallocate(_data, _capacity);
			_data = nullptr;
			_size = 0;
			_capacity = 0;
		}

		void copy_from(const BSStringT& a_rhs)
		{
			release();

			_size = a_rhs._size;
			_capacity = a_rhs._capacity;
			_data = allocator_type::allocate(_capacity);

			std::uninitialized_copy_n(a_rhs._data, _size, _data);
		}

		void move_from(BSStringT&& a_rhs)
		{
			release();

			_data = a_rhs._data;
			_size = a_rhs._size;
			_capacity = a_rhs._capacity;

			a_rhs._data = nullptr;
			a_rhs._size = 0;
			a_rhs._capacity = 0;
		}

		pointer   _data{ nullptr };  // ??
		size_type _size{ 0 };        // ??
		size_type _capacity{ 0 };    // ??
	};

	template <std::uint16_t N>
	using BSStaticStringT = BSStringT<char, N, FixedLengthMemoryManagementPol>;
}
