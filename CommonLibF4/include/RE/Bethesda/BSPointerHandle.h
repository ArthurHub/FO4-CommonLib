#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class Actor;
	class HandleManager;
	class Projectile;
	class TESObjectREFR;

	template <std::uint32_t = 21, std::uint32_t = 5>
	class BSUntypedPointerHandle;

	template <class, class = BSUntypedPointerHandle<>>
	class BSPointerHandle;

	template <class, class = HandleManager>
	class BSPointerHandleManagerInterface;

	template <std::uint32_t FREE_LIST_BITS, std::uint32_t AGE_SHIFT>
	class BSUntypedPointerHandle
	{
	public:
		using value_type = std::uint32_t;

		enum : std::uint32_t
		{
			kFreeListBits = FREE_LIST_BITS,
			kAgeBits = AGE_SHIFT,   // how many bits the age has, above the index's kFreeListBits
			kAgeShift = AGE_SHIFT,  // the same number: the age isn't shifted by it but by kFreeListBits
		};

		BSUntypedPointerHandle() noexcept = default;
		BSUntypedPointerHandle(const BSUntypedPointerHandle&) noexcept = default;

		explicit BSUntypedPointerHandle(value_type a_handle) noexcept :
			_handle(a_handle)
		{}

		~BSUntypedPointerHandle() noexcept { reset(); }

		BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle&) noexcept = default;

		BSUntypedPointerHandle& operator=(value_type a_rhs) noexcept
		{
			_handle = a_rhs;
			return *this;
		}

		[[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
		[[nodiscard]] bool has_value() const noexcept { return _handle != 0; }

		[[nodiscard]] value_type value() const noexcept { return _handle; }

		void reset() noexcept { _handle = 0; }

		[[nodiscard]] friend bool operator==(const BSUntypedPointerHandle& a_lhs, const BSUntypedPointerHandle& a_rhs) noexcept
		{
			return a_lhs.value() == a_rhs.value();
		}

	private:
		// members
		value_type _handle{ 0 };  // 0
	};

	extern template class BSUntypedPointerHandle<>;

	template <class T, class Handle>
	class BSPointerHandle
	{
	public:
		using native_handle_type = typename Handle::value_type;

		BSPointerHandle() noexcept = default;

		template <class Y>
		BSPointerHandle(BSPointerHandle<Y, Handle> a_rhs) noexcept  //
			requires(std::convertible_to<Y*, T*>)
			:
			_handle(a_rhs._handle)
		{}

		template <class Y>
		explicit BSPointerHandle(Y* a_rhs)  //
			requires(std::convertible_to<Y*, T*>)
		{
			get_handle(a_rhs);
		}

		// A handle from the value native_handle() gave, as code that keeps it in plain data hands it back; get() still
		// checks the value's age, so a value whose reference is gone resolves to nothing.
		explicit BSPointerHandle(native_handle_type a_handle) noexcept :
			_handle(a_handle)
		{}

		~BSPointerHandle() noexcept = default;

		template <class Y>
		BSPointerHandle& operator=(BSPointerHandle<Y, Handle> a_rhs) noexcept  //
			requires(std::convertible_to<Y*, T*>)
		{
			_handle = a_rhs._handle;
			return *this;
		}

		template <class Y>
		BSPointerHandle& operator=(Y* a_rhs)  //
			requires(std::convertible_to<Y*, T*>)
		{
			get_handle(a_rhs);
			return *this;
		}

		void reset() noexcept { _handle.reset(); }

		[[nodiscard]] NiPointer<T> get() const
		{
			NiPointer<T> ptr;
			get_smartptr(ptr);
			return ptr;
		}

		[[nodiscard]] native_handle_type native_handle() const noexcept
		{
			return _handle.value();
		}

		[[nodiscard]] explicit operator bool() const noexcept { return _handle.has_value(); }

		[[nodiscard]] friend bool operator==(const BSPointerHandle& a_lhs, const BSPointerHandle& a_rhs) noexcept
		{
			return a_lhs._handle == a_rhs._handle;
		}

		/**
		 * The object, held for as long as the returned pointer lives. It is null when the object is gone, which a handle
		 * that isn't empty doesn't rule out: use get() and check it unless the object is known to exist.
		 */
		[[nodiscard]] NiPointer<T> operator*() const
		{
			assert(static_cast<bool>(*this));
			return get();
		}

		[[nodiscard]] NiPointer<T> operator->() const
		{
			assert(static_cast<bool>(*this));
			return get();
		}

	private:
		template <class, class>
		friend class BSPointerHandle;

		void get_handle(T* a_ptr);
		bool get_smartptr(NiPointer<T>& a_smartPointerOut) const;

		Handle _handle;  // 00
	};

	extern template class BSPointerHandle<Actor>;
	extern template class BSPointerHandle<Projectile>;
	extern template class BSPointerHandle<TESObjectREFR>;

	using ActorHandle = BSPointerHandle<Actor>;
	using ProjectileHandle = BSPointerHandle<Projectile>;
	using ObjectRefHandle = BSPointerHandle<TESObjectREFR>;

	template <class T>
	struct BSCRC32<BSPointerHandle<T>>
	{
	public:
		[[nodiscard]] std::uint32_t operator()(const BSPointerHandle<T>& a_handle) const noexcept
		{
			return BSCRC32<typename BSPointerHandle<T>::native_handle_type>()(a_handle.native_handle());
		}
	};

	class BSHandleRefObject;

	/**
	 * The game's table of reference handles, which BSPointerHandleManagerInterface reads: a handle's low 21 bits are its
	 * entry's index. An entry's control word repeats the handle's age bits (21-25) and has bit 26 set while it is used;
	 * its object is the reference's BSHandleRefObject (TESObjectREFR + 0x20). The index bits of an entry that is free name the next free
	 * one's index, the last one's its own; the age stays, and grows when the entry is taken.
	 */
	class HandleManager
	{
	public:
		struct Entry
		{
		public:
			[[nodiscard]] bool IsInUse() const noexcept { return (controlBits & kInUseBit) != 0; }

			// members
			std::uint32_t      controlBits;  // 00
			std::uint32_t      pad04;        // 04
			BSHandleRefObject* pointer;      // 08
		};
		static_assert(sizeof(Entry) == 0x10);

		static constexpr std::uint32_t kInUseBit{ 1u << 26 };
		static constexpr std::uint32_t kIndexMask{ 0x1FFFFF };
		static constexpr std::uint32_t kAgeMask{ 0x3E00000 };
		static constexpr std::uint32_t kNoFreeEntry{ 0xFFFFFFFF };  // GetFirstFree and GetLastFree with a full table
		static constexpr std::size_t   kEntryCount{ 0x200000 };

		/**
		 * The whole table. Read it on the game's thread or under GetLock, which the engine takes to change an entry.
		 * 1.10.163 and VR hold the table in place; 1.10.984 and later hold a pointer to it there (their code adds it to
		 * the entry's offset).
		 */
		[[nodiscard]] static std::span<Entry, kEntryCount> GetEntries()
		{
			if (REL::Module::IsNG()) {
				static REL::Relocation<Entry**> table{ REL::RelocationID(1103816, 2688744, 1103816, 4796008) };
				return std::span<Entry, kEntryCount>{ *table, kEntryCount };
			}
			static REL::Relocation<Entry(*)[kEntryCount]> entries{ REL::RelocationID(1103816, 2688744, 1103816, 4796008) };  // VR: tested
			return { *entries };
		}

		/**
		 * The first free entry's index, kNoFreeEntry with none left. Free entries are linked through their control words.
		 */
		[[nodiscard]] static std::uint32_t& GetFirstFree()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::RelocationID(665313, 2688741, 665313, 4796005) };  // VR: checked
			return *data;
		}

		/**
		 * The last free entry's index, behind which Destroy puts the next one.
		 */
		[[nodiscard]] static std::uint32_t& GetLastFree()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::RelocationID(1566197, 2688742, 1566197, 4796006) };  // VR: checked
			return *data;
		}

		/**
		 * The table's lock. CreateHandle and Destroy hold it for writing.
		 */
		[[nodiscard]] static BSReadWriteLock& GetLock()
		{
			static REL::Relocation<BSReadWriteLock*> data{ REL::RelocationID(884415, 2688743, 884415, 4796007) };  // VR: checked
			return *data;
		}

		/**
		 * Fills the free list with the whole table, at the start of the game. 1.10.984 and later have it inlined.
		 */
		static void InitSDM()
		{
			using func_t = decltype(&HandleManager::InitSDM);
			static REL::Relocation<func_t> func{ REL::RelocationID(354567, 0) };  // VR: checked
			return func();
		}
	};

	template <class T, class Manager>
	class BSPointerHandleManagerInterface
	{
	public:
		static BSPointerHandle<T> CreateHandle(T* a_ptr)
		{
			using func_t = decltype(&BSPointerHandleManagerInterface<T, Manager>::CreateHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(224532, 2188375) };
			return func(a_ptr);
		}

		static BSPointerHandle<T> GetHandle(T* a_ptr)
		{
			using func_t = decltype(&BSPointerHandleManagerInterface<T, Manager>::GetHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(901626, 2188676) };
			return func(a_ptr);
		}

		static bool GetSmartPointer(const BSPointerHandle<T>& a_handle, NiPointer<T>& a_smartPointerOut)
		{
			using func_t = bool (*)(const BSPointerHandle<T>&, NiPointer<T>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(967277, 2188681) };
			return func(a_handle, a_smartPointerOut);
		}

		static NiPointer<T> GetSmartPointer(const BSPointerHandle<T>& a_handle)
		{
			NiPointer<T> result;
			GetSmartPointer(a_handle, result);
			return result;
		}

		/**
		 * Frees the manager's entry of a_handle when it is still current: the object loses its handle (every holder's
		 * copy stops resolving), its reference from the entry is released, the entry goes on the free list. a_handle
		 * keeps its value. The engine calls it when the object goes.
		 */
		static void Destroy(BSPointerHandle<T>& a_handle)
		{
			using func_t = decltype(&BSPointerHandleManagerInterface<T, Manager>::Destroy);
			static REL::Relocation<func_t> func{ REL::RelocationID(290360, 2192436) };  // VR: tested
			return func(a_handle);
		}
	};

	extern template class BSPointerHandleManagerInterface<Actor>;
	extern template class BSPointerHandleManagerInterface<Projectile>;
	extern template class BSPointerHandleManagerInterface<TESObjectREFR>;

	template <class T, class Handle>
	void BSPointerHandle<T, Handle>::get_handle(T* a_ptr)
	{
		*this = BSPointerHandleManagerInterface<T>::GetHandle(a_ptr);
	}

	template <class T, class Handle>
	bool BSPointerHandle<T, Handle>::get_smartptr(NiPointer<T>& a_smartPointerOut) const
	{
		return BSPointerHandleManagerInterface<T>::GetSmartPointer(*this, a_smartPointerOut);
	}
}
