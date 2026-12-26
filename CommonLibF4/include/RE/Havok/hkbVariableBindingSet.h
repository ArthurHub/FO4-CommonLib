#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkClass.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbVariableBindingSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbVariableBindingSet };
		static constexpr auto VTABLE{ VTABLE::hkbVariableBindingSet };

		struct Binding
		{
		public:
			enum class BindingType : std::int8_t
			{
				kVariable = 0,
				kCharacterProperty = 1
			};

			enum class InternalBindingFlags : std::int8_t
			{
				kNone = 0,
				kOutput = 1
			};

			// members
			hkStringPtr                                memberPath;             // 00
			void*                                      memberClass;            // 08
			std::int32_t                               offsetInObjectPlusOne;  // 10
			std::int32_t                               offsetInArrayPlusOne;   // 14
			std::int32_t                               rootVariableIndex;      // 18
			std::int32_t                               variableIndex;          // 1C
			std::int8_t                                bitIndex;               // 20 - default -1
			hkEnum<BindingType, std::int8_t>           bindingType;            // 21
			hkEnum<hkClassMember::Type, std::uint8_t>  memberType;             // 22
			std::int8_t                                variableType;           // 23
			hkFlags<InternalBindingFlags, std::int8_t> flags;                  // 24
		};
		static_assert(sizeof(Binding) == 0x28);

		// members
		hkArray<Binding> bindings;                // 10
		std::int32_t     indexOfBindingToEnable;  // 20 - default -1
		hkBool           hasOutputBinding;        // 24
		hkBool           initializedOffsets;      // 25
	};
	static_assert(sizeof(hkbVariableBindingSet) == 0x28);
}
