#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/TypeInfo.h"
#include "RE/Bethesda/BSScript/Variable.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/msvc/functional.h"

namespace RE
{
	// The game's std::function, which the VM takes its argument and filter callables as. NG was built with a newer MSVC
	// whose std::function matches ours; OG and VR were built with an older one, 0x20 bytes with its proxy at 0x18, which
	// std::function would hand them at the wrong offset. A build that includes NG keeps std::function in the signatures,
	// so IVirtualMachine's variadic DispatchStaticCall / DispatchMethodCall reach OG and VR through the vtable slot instead.
#ifdef ENABLE_FALLOUT_NG
	template <class F>
	using BSTThreadScrapFunction = std::function<F>;
#else
	template <class F>
	using BSTThreadScrapFunction = msvc::function<F>;
#endif

	namespace BSScript
	{
		class ErrorLogger;
		class Object;
		class TypeInfo;
		class Variable;

		class Array :
			public BSIntrusiveRefCounted  // 00
		{
		public:
			using value_type = Variable;
			using size_type = std::uint32_t;
			using difference_type = std::int32_t;
			using reference = value_type&;
			using const_reference = const value_type&;
			using pointer = value_type*;
			using const_pointer = const value_type*;
			using iterator = value_type*;
			using const_iterator = const value_type*;
			using reverse_iterator = std::reverse_iterator<iterator>;
			using const_reverse_iterator = std::reverse_iterator<const_iterator>;

			Array() = default;
			Array(const TypeInfo& a_type, std::uint32_t a_size) { ctor(a_type, a_size); }
			~Array();

			F4_HEAP_REDEFINE_NEW(Array);

			[[nodiscard]] reference       operator[](size_type a_pos);
			[[nodiscard]] const_reference operator[](size_type a_pos) const;

			[[nodiscard]] reference       front();
			[[nodiscard]] const_reference front() const;

			[[nodiscard]] reference       back();
			[[nodiscard]] const_reference back() const;

			[[nodiscard]] pointer       data() noexcept;
			[[nodiscard]] const_pointer data() const noexcept;

			[[nodiscard]] iterator       begin() noexcept;
			[[nodiscard]] const_iterator begin() const noexcept;
			[[nodiscard]] const_iterator cbegin() const noexcept;

			[[nodiscard]] iterator       end() noexcept;
			[[nodiscard]] const_iterator end() const noexcept;
			[[nodiscard]] const_iterator cend() const noexcept;

			[[nodiscard]] reverse_iterator       rbegin() noexcept;
			[[nodiscard]] const_reverse_iterator rbegin() const noexcept;
			[[nodiscard]] const_reverse_iterator crbegin() const noexcept;

			[[nodiscard]] reverse_iterator       rend() noexcept;
			[[nodiscard]] const_reverse_iterator rend() const noexcept;
			[[nodiscard]] const_reverse_iterator crend() const noexcept;

			[[nodiscard]] bool empty() const noexcept;

			[[nodiscard]] size_type size() const noexcept;

			[[nodiscard]] size_type max_size() const noexcept;

			[[nodiscard]] TypeInfo&       type_info();
			[[nodiscard]] const TypeInfo& type_info() const;

			[[nodiscard]] TypeInfo::RawType type() const;

			/**
			 * Hands each element a_isObj accepts to a_print (through Variable::DumpToLogIfObjIs), for the VM's dump of
			 * the variables that point at an object. The game's function objects are the old MSVC layout on 1.10.163
			 * and VR: a flat build's std::function reaches 1.10.163 in the wrong layout, as for IVirtualMachine::SendEvent.
			 */
			void DumpToLogIfObjIs(ErrorLogger& a_log, const BSTThreadScrapFunction<bool(Object&)>& a_isObj, const BSTThreadScrapFunction<void(BSFixedString&)>& a_print)
			{
				using func_t = decltype(&Array::DumpToLogIfObjIs);
				static REL::Relocation<func_t> func{ REL::RelocationID(1441254, 2314919) };  // VR: checked
				return func(this, a_log, a_isObj, a_print);
			}

		private:
			Array* ctor(const TypeInfo& a_type, std::uint32_t a_size);

		public:
			// members
			TypeInfo           elementType;   // 08
			BSSpinLock         elementsLock;  // 10
			BSTArray<Variable> elements;      // 18
		};
		static_assert(sizeof(Array) == 0x30);
	}
}
