#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSScript/TypeInfo.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		class IFunction;

		struct PropertyTypeInfo
		{
		public:
			enum class Permissions
			{
			};

			/**
			 * The function that reads the property. An auto property gets one made; a_function stays as it is when there is neither.
			 */
			void GetGetFunction(BSTSmartPointer<IFunction>& a_function)
			{
				using func_t = decltype(&PropertyTypeInfo::GetGetFunction);
				static REL::Relocation<func_t> func{ REL::RelocationID(796559, 2315611) };  // VR: checked
				return func(this, a_function);
			}

			/**
			 * The function that writes the property. An auto property gets one made; a_function stays as it is when there is neither.
			 */
			void GetSetFunction(BSTSmartPointer<IFunction>& a_function)
			{
				using func_t = decltype(&PropertyTypeInfo::GetSetFunction);
				static REL::Relocation<func_t> func{ REL::RelocationID(1393798, 2315612) };  // VR: checked
				return func(this, a_function);
			}

			// members
			BSFixedString                            parentObjName;  // 00
			BSFixedString                            propertyName;   // 08
			TypeInfo                                 type;           // 10
			REX::EnumSet<Permissions, std::uint32_t> permissions;    // 18
			std::uint32_t                            pad1C;          // 1C
			BSTSmartPointer<IFunction>               getFunction;    // 20
			BSTSmartPointer<IFunction>               setFunction;    // 28
			std::uint32_t                            autoVarIndex;   // 30
			std::uint32_t                            userFlags;      // 34
			BSFixedString                            docString;      // 38
		};
		static_assert(sizeof(PropertyTypeInfo) == 0x40);
	}
}
