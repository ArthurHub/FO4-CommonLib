#pragma once

namespace RE
{
	/**
	 * Havok's string: a pointer whose lowest bit says that the string is its own copy, which the destructor frees.
	 */
	class hkStringPtr
	{
	public:
		using size_type = std::int32_t;

		hkStringPtr() = default;

		/**
		 * Copies the string, with the calling thread's hkMemoryRouter.
		 */
		hkStringPtr(const char* a_string)
		{
			using func_t = void (*)(hkStringPtr*, const char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1051944, 2255573) };  // VR: verified
			func(this, a_string);
		}

		~hkStringPtr()
		{
			using func_t = void (*)(hkStringPtr*);
			static REL::Relocation<func_t> func{ REL::RelocationID(693019, 2255577) };  // VR: checked
			func(this);
		}

		hkStringPtr(const hkStringPtr&) = delete;
		hkStringPtr& operator=(const hkStringPtr&) = delete;

		// nullptr when there is no string
		[[nodiscard]] const char* data() const noexcept { return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(stringAndFlag) & ~static_cast<std::uintptr_t>(kManaged)); }
		[[nodiscard]] const char* c_str() const noexcept { return data(); }
		[[nodiscard]] bool        empty() const noexcept { return size() == 0; }
		[[nodiscard]] size_type   size() const noexcept { return data() ? static_cast<size_type>(std::strlen(data())) : 0; }
		[[nodiscard]] size_type   length() const noexcept { return size(); }

		enum : std::uint32_t
		{
			kManaged = 1
		};

		// members
		const char* stringAndFlag{ nullptr };  // 00
	};
	static_assert(sizeof(hkStringPtr) == 0x8);
}
