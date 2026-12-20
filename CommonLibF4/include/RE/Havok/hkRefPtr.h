#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * Havok's counted pointer: it holds one reference on its object. T may be incomplete, and must be a class that
	 * starts with hkReferencedObject.
	 */
	template <class T>
	class hkRefPtr
	{
	public:
		hkRefPtr() noexcept = default;

		hkRefPtr(std::nullptr_t) noexcept {}

		hkRefPtr(T* a_ptr) :
			_ptr(a_ptr)
		{
			TryAddReference();
		}

		hkRefPtr(const hkRefPtr& a_rhs) :
			_ptr(a_rhs._ptr)
		{
			TryAddReference();
		}

		hkRefPtr(hkRefPtr&& a_rhs) noexcept :
			_ptr(std::exchange(a_rhs._ptr, nullptr))
		{}

		~hkRefPtr() { TryRemoveReference(); }

		hkRefPtr& operator=(const hkRefPtr& a_rhs) { return operator=(a_rhs._ptr); }

		hkRefPtr& operator=(hkRefPtr&& a_rhs)
		{
			if (this != std::addressof(a_rhs)) {
				TryRemoveReference();
				_ptr = std::exchange(a_rhs._ptr, nullptr);
			}
			return *this;
		}

		/**
		 * Takes a reference on the new object before it releases the old one, which may be all that keeps the new one alive.
		 */
		hkRefPtr& operator=(T* a_ptr)
		{
			if (_ptr != a_ptr) {
				const hkRefPtr old(std::move(*this));
				_ptr = a_ptr;
				TryAddReference();
			}
			return *this;
		}

		[[nodiscard]] T* get() const noexcept { return _ptr; }

		[[nodiscard]] T& operator*() const noexcept
		{
			assert(_ptr != nullptr);
			return *_ptr;
		}

		[[nodiscard]] T* operator->() const noexcept
		{
			assert(_ptr != nullptr);
			return _ptr;
		}

		[[nodiscard]] explicit operator bool() const noexcept { return _ptr != nullptr; }

		// members
		T* _ptr{ nullptr };  // 0

	private:
		void TryAddReference()
		{
			if (_ptr) {
				reinterpret_cast<const hkReferencedObject*>(_ptr)->AddReference();
			}
		}

		void TryRemoveReference()
		{
			if (_ptr) {
				reinterpret_cast<const hkReferencedObject*>(std::exchange(_ptr, nullptr))->RemoveReference();
			}
		}
	};
	static_assert(sizeof(hkRefPtr<hkReferencedObject>) == 0x8);
}
