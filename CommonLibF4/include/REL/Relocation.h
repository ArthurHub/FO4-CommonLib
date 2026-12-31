#pragma once

#include "F4SE/Trampoline.h"

#include "REL/ID.h"
#include "REL/Module.h"
#include "REL/Offset.h"

#define REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER_IMPL(a_nopropQual, a_propQual, ...)              \
	template <                                                                                    \
		class R,                                                                                  \
		class Cls,                                                                                \
		class... Args>                                                                            \
	struct member_function_pod_type<R (Cls::*)(Args...) __VA_ARGS__ a_nopropQual a_propQual>      \
	{                                                                                             \
		using type = R(__VA_ARGS__ Cls*, Args...) a_propQual;                                     \
	};                                                                                            \
                                                                                                  \
	template <                                                                                    \
		class R,                                                                                  \
		class Cls,                                                                                \
		class... Args>                                                                            \
	struct member_function_pod_type<R (Cls::*)(Args..., ...) __VA_ARGS__ a_nopropQual a_propQual> \
	{                                                                                             \
		using type = R(__VA_ARGS__ Cls*, Args..., ...) a_propQual;                                \
	};

#define REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER(a_qualifer, ...)              \
	REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER_IMPL(a_qualifer, , ##__VA_ARGS__) \
	REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER_IMPL(a_qualifer, noexcept, ##__VA_ARGS__)

#define REL_MAKE_MEMBER_FUNCTION_POD_TYPE(...)                 \
	REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER(, __VA_ARGS__)    \
	REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER(&, ##__VA_ARGS__) \
	REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER(&&, ##__VA_ARGS__)

#define REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER_IMPL(a_nopropQual, a_propQual, ...)              \
	template <                                                                                        \
		class R,                                                                                      \
		class Cls,                                                                                    \
		class... Args>                                                                                \
	struct member_function_non_pod_type<R (Cls::*)(Args...) __VA_ARGS__ a_nopropQual a_propQual>      \
	{                                                                                                 \
		using type = R&(__VA_ARGS__ Cls*, void*, Args...)a_propQual;                                  \
	};                                                                                                \
                                                                                                      \
	template <                                                                                        \
		class R,                                                                                      \
		class Cls,                                                                                    \
		class... Args>                                                                                \
	struct member_function_non_pod_type<R (Cls::*)(Args..., ...) __VA_ARGS__ a_nopropQual a_propQual> \
	{                                                                                                 \
		using type = R&(__VA_ARGS__ Cls*, void*, Args..., ...)a_propQual;                             \
	};

#define REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER(a_qualifer, ...)              \
	REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER_IMPL(a_qualifer, , ##__VA_ARGS__) \
	REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER_IMPL(a_qualifer, noexcept, ##__VA_ARGS__)

#define REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE(...)                 \
	REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER(, __VA_ARGS__)    \
	REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER(&, ##__VA_ARGS__) \
	REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER(&&, ##__VA_ARGS__)

namespace REL
{
	template <class>
	class Relocation;

	namespace detail
	{
		class memory_map
		{
		public:
			memory_map() noexcept = default;

			memory_map(const memory_map&) = delete;

			memory_map(memory_map&& a_rhs) noexcept :
				_mapping(a_rhs._mapping),
				_view(a_rhs._view)
			{
				a_rhs._mapping = nullptr;
				a_rhs._view = nullptr;
			}

			~memory_map() { close(); }

			memory_map& operator=(const memory_map&) = delete;

			memory_map& operator=(memory_map&& a_rhs) noexcept
			{
				if (this != std::addressof(a_rhs)) {
					_mapping = a_rhs._mapping;
					a_rhs._mapping = nullptr;

					_view = a_rhs._view;
					a_rhs._view = nullptr;
				}
				return *this;
			}

			[[nodiscard]] void* data() noexcept { return _view; }

			bool open(stl::zwstring a_name, std::size_t a_size);

			bool create(stl::zwstring a_name, std::size_t a_size);

			void close();

		private:
			void* _mapping{ nullptr };
			void* _view{ nullptr };
		};

		template <class>
		struct member_function_pod_type;

		REL_MAKE_MEMBER_FUNCTION_POD_TYPE();
		REL_MAKE_MEMBER_FUNCTION_POD_TYPE(const);
		REL_MAKE_MEMBER_FUNCTION_POD_TYPE(volatile);
		REL_MAKE_MEMBER_FUNCTION_POD_TYPE(const volatile);

		template <class F>
		using member_function_pod_type_t = typename member_function_pod_type<F>::type;

		template <class>
		struct member_function_non_pod_type;

		REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE();
		REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE(const);
		REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE(volatile);
		REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE(const volatile);

		template <class F>
		using member_function_non_pod_type_t = typename member_function_non_pod_type<F>::type;

		template <class>
		struct function_result;

		template <class R, class... Args>
		struct function_result<R(Args...)>
		{
			using type = R;
		};

		template <class R, class... Args>
		struct function_result<R(Args...) noexcept>
		{
			using type = R;
		};

		template <class R, class... Args>
		struct function_result<R(Args..., ...)>
		{
			using type = R;
		};

		template <class R, class... Args>
		struct function_result<R(Args..., ...) noexcept>
		{
			using type = R;
		};

		/**
		 * Whether a non-static member function returning R writes it to a place the caller passes after `this` (rdx) and
		 * returns that place: MSVC x64 does so for every class or union, whatever its size or triviality. Scalars, enums,
		 * pointers and references come back in rax. https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention
		 */
		template <class R>
		inline constexpr bool member_returns_through_place_v = std::is_class_v<R> || std::is_union_v<R>;

		template <class F, class = void>
		struct invokes_with_result_place :
			std::false_type
		{
		};

		template <class F>
		struct invokes_with_result_place<F, std::enable_if_t<std::is_member_function_pointer_v<F>>> :
			std::bool_constant<member_returns_through_place_v<typename function_result<member_function_pod_type_t<F>>::type>>
		{
		};

		/**
		 * Whether REL::invoke calls F with a place for its result after `this`: F is a member function pointer whose result
		 * is a class or union. Any other F, a free or static function among them, is called as declared, so the compiler's
		 * own rule for it holds (a trivial 1/2/4/8-byte struct in rax, any other class through a place in rcx).
		 */
		template <class F>
		inline constexpr bool invokes_with_result_place_v = invokes_with_result_place<std::remove_cvref_t<F>>::value;

		/**
		 * Calls a_func, which takes the object, then the place for its R result, then the arguments, and returns that
		 * result. What the function wrote is moved out and destroyed here, as it would be for a call the compiler made.
		 */
		template <
			class R,
			class Func,
			class First,
			class... Rest>
		R call_with_result_place(Func* a_func, First&& a_first, Rest&&... a_rest)
		{
			alignas(R) std::byte result[sizeof(R)]{};

			struct destroyer
			{
				~destroyer() { std::destroy_at(std::addressof(object)); }

				R& object;
			};
			const destroyer written{ a_func(std::forward<First>(a_first), std::addressof(result), std::forward<Rest>(a_rest)...) };
			return std::move(written.object);
		}

		/**
		 * Calls a member function that writes its result to a place the caller gives, and returns that result.
		 */
		template <
			class F,
			class First,
			class... Rest>
		std::invoke_result_t<F, First, Rest...> invoke_member_function_non_pod(F&& a_func, First&& a_first, Rest&&... a_rest)  //
			noexcept(std::is_nothrow_invocable_v<F, First, Rest...>)
		{
			using func_t = member_function_non_pod_type_t<std::remove_cvref_t<F>>;
			auto func = stl::unrestricted_cast<func_t*>(std::forward<F>(a_func));
			return call_with_result_place<std::invoke_result_t<F, First, Rest...>>(func, std::forward<First>(a_first), std::forward<Rest>(a_rest)...);
		}

		std::optional<std::string> sha512(std::span<const std::byte> a_data);
	}

	inline constexpr std::uint8_t NOP = 0x90;
	inline constexpr std::uint8_t RET = 0xC3;
	inline constexpr std::uint8_t INT3 = 0xCC;

	/**
	 * Calls a_func at its address as the game's compiled code expects: a member function pointer as a free function
	 * taking the object first, with the place for a class or union result after it (detail::invokes_with_result_place_v);
	 * anything else as declared.
	 */
	template <class F, class... Args>
	std::invoke_result_t<F, Args...> invoke(F&& a_func, Args&&... a_args)  //
		noexcept(std::is_nothrow_invocable_v<F, Args...>)                  //
		requires(std::invocable<F, Args...>)
	{
		if constexpr (std::is_member_function_pointer_v<std::decay_t<F>>) {
			if constexpr (detail::invokes_with_result_place_v<F>) {
				return detail::invoke_member_function_non_pod(std::forward<F>(a_func), std::forward<Args>(a_args)...);
			} else {  // a scalar, enum, pointer or reference result comes back in rax, as from a free function
				using func_t = detail::member_function_pod_type_t<std::decay_t<F>>;
				auto func = stl::unrestricted_cast<func_t*>(std::forward<F>(a_func));
				return func(std::forward<Args>(a_args)...);
			}
		} else {
			return std::forward<F>(a_func)(std::forward<Args>(a_args)...);
		}
	}

	void safe_write(std::uintptr_t a_dst, const void* a_src, std::size_t a_count);

	template <std::integral T>
	void safe_write(std::uintptr_t a_dst, const T& a_data)
	{
		safe_write(a_dst, std::addressof(a_data), sizeof(T));
	}

	template <class T>
	void safe_write(std::uintptr_t a_dst, std::span<T> a_data)
	{
		safe_write(a_dst, a_data.data(), a_data.size_bytes());
	}

	void safe_fill(std::uintptr_t a_dst, std::uint8_t a_value, std::size_t a_count);

	namespace detail
	{
		[[nodiscard]] std::string no_address_message(std::string_view a_binding, std::string_view a_gameVersion);

		/**
		 * A place inside what is at a_address: still 0 when the running game lacks that.
		 */
		[[nodiscard]] constexpr std::uintptr_t add_offset(std::uintptr_t a_address, std::ptrdiff_t a_offset) noexcept
		{
			return a_address ? a_address + a_offset : 0;
		}

		/**
		 * An ID or offset assigned to a Relocation, with the line that assigns it: operator= takes no default argument.
		 */
		template <class T>
		struct located
		{
			located(T a_id, std::source_location a_where = std::source_location::current()) :
				id(a_id), where(a_where)
			{}

			// members
			T                    id;
			std::source_location where;
		};
	}

	/**
	 * An engine function or data address used as T. Check address() for zero on runtimes that may lack it.
	 * Calling, reading or writing through a missing relocation reports the binding's location and terminates the process.
	 */
	template <class T = std::uintptr_t>
	class Relocation
	{
	public:
		using value_type =
			std::conditional_t<
				std::is_member_pointer_v<T> || std::is_function_v<std::remove_pointer_t<T>>,
				std::decay_t<T>,
				T>;

		constexpr Relocation() noexcept = default;

		explicit constexpr Relocation(std::uintptr_t a_address, std::source_location a_where = std::source_location::current()) noexcept :
			_impl{ a_address }, _where{ a_where } {}

		explicit Relocation(Offset a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ a_offset.address() }, _where{ a_where } {}

		explicit Relocation(VariantOffset a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ a_offset.address() }, _where{ a_where } {}

		explicit Relocation(ID a_id, std::source_location a_where = std::source_location::current()) :
			_impl{ a_id.address() }, _where{ a_where } {}

		explicit Relocation(ID a_id, std::ptrdiff_t a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ detail::add_offset(a_id.address(), a_offset) }, _where{ a_where } {}

		explicit Relocation(ID a_id, Offset a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ detail::add_offset(a_id.address(), a_offset.offset()) }, _where{ a_where } {}

		explicit Relocation(ID a_id, VariantOffset a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ detail::add_offset(a_id.address(), a_offset.offset()) }, _where{ a_where } {}

		explicit Relocation(RelocationID a_id, std::source_location a_where = std::source_location::current()) :
			_impl{ a_id.address() }, _where{ a_where } {}

		explicit Relocation(RelocationID a_id, std::ptrdiff_t a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ detail::add_offset(a_id.address(), a_offset) }, _where{ a_where } {}

		explicit Relocation(RelocationID a_id, Offset a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ detail::add_offset(a_id.address(), a_offset.offset()) }, _where{ a_where } {}

		explicit Relocation(RelocationID a_id, VariantOffset a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ detail::add_offset(a_id.address(), a_offset.offset()) }, _where{ a_where } {}

		explicit Relocation(VariantID a_id, std::source_location a_where = std::source_location::current()) :
			_impl{ a_id.address() }, _where{ a_where } {}

		explicit Relocation(VariantID a_id, std::ptrdiff_t a_offset, std::source_location a_where = std::source_location::current()) :
			_impl{ detail::add_offset(a_id.address(), a_offset) }, _where{ a_where } {}

		constexpr Relocation& operator=(std::uintptr_t a_address) noexcept
		{
			_impl = a_address;
			return *this;
		}

		Relocation& operator=(detail::located<Offset> a_id)
		{
			return *this = Relocation(a_id.id, a_id.where);
		}

		Relocation& operator=(detail::located<VariantOffset> a_id)
		{
			return *this = Relocation(a_id.id, a_id.where);
		}

		Relocation& operator=(detail::located<ID> a_id)
		{
			return *this = Relocation(a_id.id, a_id.where);
		}

		Relocation& operator=(detail::located<RelocationID> a_id)
		{
			return *this = Relocation(a_id.id, a_id.where);
		}

		Relocation& operator=(detail::located<VariantID> a_id)
		{
			return *this = Relocation(a_id.id, a_id.where);
		}

		template <class U = value_type>
		[[nodiscard]] decltype(auto) operator*() const noexcept
			requires(std::is_pointer_v<U>)
		{
			return *get();
		}

		template <class U = value_type>
		[[nodiscard]] auto operator->() const noexcept
			requires(std::is_pointer_v<U>)
		{
			return get();
		}

		template <class... Args>
		std::invoke_result_t<const value_type&, Args...> operator()(Args&&... a_args) const
			noexcept(std::is_nothrow_invocable_v<const value_type&, Args...>)
			requires(std::invocable<const value_type&, Args...>)
		{
			return REL::invoke(get(), std::forward<Args>(a_args)...);
		}

		// Returns zero if the runtime lacks this address.
		[[nodiscard]] constexpr std::uintptr_t address() const noexcept { return _impl; }

		// The line that made the relocation or last assigned an ID to it: the binding the stop names.
		[[nodiscard]] constexpr const std::source_location& where() const noexcept { return _where; }
		[[nodiscard]] std::size_t                           offset() const { return _impl - base(); }

		[[nodiscard]] value_type get() const
			noexcept(std::is_nothrow_copy_constructible_v<value_type>)
		{
			return stl::unrestricted_cast<value_type>(used_address());
		}

		void write(const void* a_src, std::size_t a_count)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			safe_write(used_address(), a_src, a_count);
		}

		template <std::integral U>
		void write(const U& a_data)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			safe_write(used_address(), std::addressof(a_data), sizeof(U));
		}

		void write(const std::initializer_list<std::uint8_t> a_data)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			safe_write(used_address(), a_data.begin(), a_data.size());
		}

		template <class U>
		void write(const std::span<U> a_data)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			safe_write(used_address(), a_data.data(), a_data.size_bytes());
		}

		template <std::size_t N>
		std::uintptr_t write_branch(const std::uintptr_t a_dst)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			return F4SE::GetTrampoline().write_branch<N>(used_address(), a_dst);
		}

		template <std::size_t N, class F>
		std::uintptr_t write_branch(const F a_dst)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			return F4SE::GetTrampoline().write_branch<N>(used_address(), stl::unrestricted_cast<std::uintptr_t>(a_dst));
		}

		template <std::size_t N>
		std::uintptr_t write_call(const std::uintptr_t a_dst)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			return F4SE::GetTrampoline().write_call<N>(used_address(), a_dst);
		}

		template <std::size_t N, class F>
		std::uintptr_t write_call(const F a_dst)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			return F4SE::GetTrampoline().write_call<N>(used_address(), stl::unrestricted_cast<std::uintptr_t>(a_dst));
		}

		void write_fill(const std::uint8_t a_value, const std::size_t a_count)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			safe_fill(used_address(), a_value, a_count);
		}

		/**
		 * Puts a_newFunc in the vtable's slot and returns what was there. The caller has that only once a_newFunc can be
		 * called: where another thread may call the slot now, a_newFunc has to work before the result is stored.
		 */
		template <class U = value_type>
		std::uintptr_t write_vfunc(std::size_t a_idx, std::uintptr_t a_newFunc)
			requires(std::same_as<U, std::uintptr_t>)
		{
			const auto addr = used_address() + (sizeof(void*) * a_idx);
			const auto result = *reinterpret_cast<std::uintptr_t*>(addr);
			safe_write(addr, a_newFunc);
			return result;
		}

		template <class F>
		std::uintptr_t write_vfunc(std::size_t a_idx, F a_newFunc)
			requires(std::same_as<value_type, std::uintptr_t>)
		{
			return write_vfunc(a_idx, stl::unrestricted_cast<std::uintptr_t>(a_newFunc));
		}

	private:
		// clang-format off
        [[nodiscard]] static std::uintptr_t base() { return Module::get().base(); }
		// clang-format on

		/**
		 * The address for a use of it. The stop is out of line, so a use costs one branch that is never taken.
		 */
		[[nodiscard]] std::uintptr_t used_address() const noexcept
		{
			if (_impl == 0) [[unlikely]] {
				detail::fail_no_address(_where);
			}
			return _impl;
		}

		std::uintptr_t       _impl{ 0 };
		std::source_location _where{};
	};

	/**
     * Return the correct value of two choices between VR and F4 versions of FALLOUT.
     *
     * <p>
     * This is commonly used to select between relative offsets within a function, when hooking a call instruction.
     * In such cases the function can be identified by its Address Library ID, but the offset within the function
     * may vary between FALLOUT versions. This selection is made at runtime, allowing the same compiled code to run
     * in multiple versions of FALLOUT.
     * </p>
     *
     * @tparam T the type of value to return.
     * @param a_f4AndVR the value to use for F4 and VR.
	 * @param a_ng the value to use for NG.
     * @return Either <code>a_f4AndVR</code> if the current runtime is FALLOUT SE or VR, or <code>a_ae</code> if the runtime is AE.
     */
	template <class T>
	[[nodiscard]] FALLOUT_ADDR T Relocate([[maybe_unused]] T&& a_f4AndVR, [[maybe_unused]] T&& a_ng) noexcept
	{
#ifndef ENABLE_FALLOUT_NG
		return a_f4AndVR;
#elif !defined(ENABLE_FALLOUT_F4) && !defined(ENABLE_FALLOUT_VR)
		return a_ng;
#else
		return Module::IsNG() ? a_ng : a_f4AndVR;
#endif
	}

	/**
     * Return the correct value of two choices between original, NG and VR versions of FALLOUT.
     *
     * <p>
     * This is commonly used to select between relative offsets within a function, when hooking a call instruction.
     * In such cases the function can be identified by its Address Library ID, but the offset within the function
     * may vary between FALLOUT versions. This selection is made at runtime, allowing the same compiled code to run
     * in multiple versions of FALLOUT.
     * </p>
     *
     * @tparam T the type of value to return.
     * @param a_f4 the value to use for F4.
     * @param a_ng the value to use for NG.
     * @param a_vr the value to use for VR.
     * @return Either <code>a_f4</code> if the current runtime is F4, or <code>a_vr</code> if the runtime is VR
     */
	template <class T>
	[[nodiscard]] FALLOUT_REL T Relocate(
		[[maybe_unused]] T a_f4,
		[[maybe_unused]] T a_ng,
		[[maybe_unused]] T a_vr) noexcept
	{
#if !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_VR)
		return a_f4;
#elif !defined(ENABLE_FALLOUT_F4) && !defined(ENABLE_FALLOUT_VR)
		return a_ng;
#elif !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
		return a_vr;
#else
		switch (Module::get().GetRuntime()) {
		case Module::Runtime::NG:
		case Module::Runtime::AE:
			return a_ng;
		case Module::Runtime::VR:
			return a_vr;
		default:
			return a_f4;
		}
#endif
	}

	namespace detail
	{
		template <class T>
		struct RelocateVirtualHelper
		{
		};

		template <class Ret, class This>
		struct RelocateVirtualHelper<Ret(This*)>
		{
			using this_type = This;
			using return_type = Ret;
			using function_type = Ret(This*);
			using place_function_type = std::add_lvalue_reference_t<Ret>(This*, void*);
		};

		template <class Ret, class This, class... Args>
		struct RelocateVirtualHelper<Ret(This*, Args...)>
		{
			using this_type = This;
			using return_type = Ret;
			using function_type = Ret(This*, Args...);
			using place_function_type = std::add_lvalue_reference_t<Ret>(This*, void*, Args...);
		};

		template <class Ret, class This>
		struct RelocateVirtualHelper<Ret (This::*)()>
		{
			using this_type = This;
			using return_type = Ret;
			using function_type = Ret(This*);
			using place_function_type = std::add_lvalue_reference_t<Ret>(This*, void*);
		};

		template <class Ret, class This, class... Args>
		struct RelocateVirtualHelper<Ret (This::*)(Args...)>
		{
			using this_type = This;
			using return_type = Ret;
			using function_type = Ret(This*, Args...);
			using place_function_type = std::add_lvalue_reference_t<Ret>(This*, void*, Args...);
		};

		template <class Ret, class This>
		struct RelocateVirtualHelper<Ret (This::*)() const>
		{
			using this_type = const This;
			using return_type = Ret;
			using function_type = Ret(const This*);
			using place_function_type = std::add_lvalue_reference_t<Ret>(const This*, void*);
		};

		template <class Ret, class This, class... Args>
		struct RelocateVirtualHelper<Ret (This::*)(Args...) const>
		{
			using this_type = const This;
			using return_type = Ret;
			using function_type = Ret(const This*, Args...);
			using place_function_type = std::add_lvalue_reference_t<Ret>(const This*, void*, Args...);
		};
	}

	/**
	 * Invokes a virtual function in a cross-platform way where the vtable structure is variant across AE/SE and VR runtimes.
	 *
	 * <p>
	 * Some classes in Fallout VR add new virtual functions in the middle of the vtable structure, which makes it ABI-incompatible with AE/SE.
	 * A naive virtual function call, therefore, cannot work across all runtimes without the plugin being recompiled specifically for VR.
	 * This call works with types which have variant vtables to allow a non-virtual function definition to be created in the virtual function's
	 * place, and to have that call dynamically lookup the correct function based on the vtable structure expected in the current runtime.
	 * </p>
	 *
	 * @tparam Fn the type of the function being called.
	 * @tparam Args the types of the arguments being passed.
	 * @param a_f4AndNGVtableOffset the offset from the <code>this</code> pointer to the vtable with the virtual function in SE/AE.
	 * @param a_vrVtableIndex the offset from the <code>this</code> pointer to the vtable with the virtual function in VR.
	 * @param a_f4AndNGVtableIndex the index of the function in the class' vtable in F4 and NG.
	 * @param a_vrVtableIndex the index of the function in the class' vtable in VR.
	 * @param a_self the <code>this</code> argument for the call.
	 * @param a_args the remaining arguments for the call, if any.
	 * @return The result of the function call; a class or union result comes through a place passed after <code>this</code>,
	 * as MSVC returns it from any member function.
	 */
	template <class Fn, class... Args>
	[[nodiscard]] inline typename detail::RelocateVirtualHelper<Fn>::return_type RelocateVirtual(
		[[maybe_unused]] std::ptrdiff_t                        a_f4AndNGVtableOffset,
		[[maybe_unused]] std::ptrdiff_t                        a_vrVtableOffset,
		[[maybe_unused]] std::ptrdiff_t                        a_f4AndNGVtableIndex,
		[[maybe_unused]] std::ptrdiff_t                        a_vrVtableIndex,
		typename detail::RelocateVirtualHelper<Fn>::this_type* a_self, Args&&... a_args)
	{
#ifndef ENABLE_FALLOUT_VR
		const auto offset = a_f4AndNGVtableOffset;
		const auto index = a_f4AndNGVtableIndex;
#elif !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
		const auto offset = a_vrVtableOffset;
		const auto index = a_vrVtableIndex;
#else
		const auto offset = Module::IsVR() ? a_vrVtableOffset : a_f4AndNGVtableOffset;
		const auto index = Module::IsVR() ? a_vrVtableIndex : a_f4AndNGVtableIndex;
#endif
		using helper_t = detail::RelocateVirtualHelper<Fn>;
		const auto vtable = *reinterpret_cast<const std::uintptr_t*>(reinterpret_cast<std::uintptr_t>(a_self) + offset);
		const auto slot = *reinterpret_cast<const std::uintptr_t*>(vtable + index * sizeof(std::uintptr_t));
		if constexpr (detail::member_returns_through_place_v<typename helper_t::return_type>) {  // a virtual is a member function
			return detail::call_with_result_place<typename helper_t::return_type>(
				reinterpret_cast<typename helper_t::place_function_type*>(slot), a_self, std::forward<Args>(a_args)...);
		} else {
			return reinterpret_cast<typename helper_t::function_type*>(slot)(a_self, std::forward<Args>(a_args)...);
		}
	}

	/**
	 * Invokes a virtual function in a cross-platform way where the vtable structure is variant across AE/SE and VR runtimes.
	 *
	 * <p>
	 * Some classes in Fallout VR add new virtual functions in the middle of the vtable structure, which makes it ABI-incompatible with AE/SE.
	 * A naive virtual function call, therefore, cannot work across all runtimes without the plugin being recompiled specifically for VR.
	 * This call works with types which have variant vtables to allow a non-virtual function definition to be created in the virtual function's
	 * place, and to have that call dynamically lookup the correct function based on the vtable structure expected in the current runtime.
	 * </p>
	 *
	 * <p>
	 * This call assumes the vtable to be used is the one at offset 0, i.e. it invokes a virtual function either on the first parent class
	 * or the current class.
	 * </p>
	 *
	 * @tparam Fn the type of the function being called.
	 * @tparam Args the types of the arguments being passed.
	 * @param a_f4AndNGVtableIndex the index of the function in the class' vtable in F4 and NG.
	 * @param a_vrVtableIndex the index of the function in the class' vtable in VR.
	 * @param a_self the <code>this</code> argument for the call.
	 * @param a_args the remaining arguments for the call, if any.
	 * @return The result of the function call.
	 */
	template <class Fn, class... Args>
	[[nodiscard]] inline typename detail::RelocateVirtualHelper<Fn>::return_type RelocateVirtual(
		std::ptrdiff_t                                         a_f4AndNGVtableIndex,
		std::ptrdiff_t                                         a_vrVtableIndex,
		typename detail::RelocateVirtualHelper<Fn>::this_type* a_self, Args&&... a_args)
	{
		return RelocateVirtual<Fn, Args...>(0, 0, a_f4AndNGVtableIndex, a_vrVtableIndex, a_self, std::forward<Args>(a_args)...);
	}

	/**
	 * Gets a member variable in a cross-platform way, using runtime-specific memory offsets.
	 *
	 * <p>
	 * This function handles the variant memory structures used in Fallout VR as compared to versions of SE.
	 * It allows a memory offset relative to the object's base address for SE (and AE) and a separate one for
	 * VR. This simplifies the process of creating functions to get member variables that are at different
	 * offsets in different runtimes from a single build.
	 * </p>
	 *
	 * @tparam T the type of the member being accessed.
	 * @tparam This the type of the target object that has the member.
	 * @param a_self the target object that has the member.
	 * @param a_f4AndNG the memory offset of the member in Fallout F4 and NG.
	 * @param a_vr the memory offset of the member in Fallout VR.
	 * @return A reference to the member.
	 */
	template <class T, class This>
	[[nodiscard]] inline T& RelocateMember(This* a_self, std::ptrdiff_t a_f4AndNG, std::ptrdiff_t a_vr)
	{
		return *reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(a_self) + Relocate(a_f4AndNG, a_f4AndNG, a_vr));
	}

	template <class T, class This>
	[[nodiscard]] inline T& RelocateMember(This* a_self, std::ptrdiff_t offset)
	{
		return *reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(a_self) + offset);
	}

	template <class T, class This>
	[[nodiscard]] inline T& RelocateMemberIf(bool condition, This* a_self, std::ptrdiff_t a, std::ptrdiff_t b)
	{
		return *reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(a_self) + (condition ? a : b));
	}

	template <class T, class This>
	[[nodiscard]] inline T& RelocateMemberIfNewer(Version v, This* a_self, std::ptrdiff_t older, std::ptrdiff_t newer)
	{
		return *reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(a_self) +
									 (REL::Module::get().version().compare(v) == std::strong_ordering::less ? older : newer));
	}
}

#undef REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE
#undef REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER
#undef REL_MAKE_MEMBER_FUNCTION_NON_POD_TYPE_HELPER_IMPL

#undef REL_MAKE_MEMBER_FUNCTION_POD_TYPE
#undef REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER
#undef REL_MAKE_MEMBER_FUNCTION_POD_TYPE_HELPER_IMPL
