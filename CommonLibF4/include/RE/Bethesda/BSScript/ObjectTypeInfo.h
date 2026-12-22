#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/IComplexType.h"
#include "RE/Bethesda/BSScript/PropertyGroupInfo.h"
#include "RE/Bethesda/BSScript/PropertyTypeInfo.h"
#include "RE/Bethesda/BSScript/Variable.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace BSScript
	{
		class IFunction;
		class IComplexType;
		class PropertyGroupInfo;

		class __declspec(novtable) ObjectTypeInfo :
			public IComplexType  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__ObjectTypeInfo };
			static constexpr auto VTABLE{ VTABLE::BSScript__ObjectTypeInfo };

			enum class LinkValidState : std::uint32_t
			{
				kNotLinked,
				kCurrentlyLinking,
				kLinkedInvalid,
				kLinkedValid
			};

			[[nodiscard]] std::uint32_t GetVariableCount() const noexcept
			{
				std::uint32_t count = 0;
				for (BSTSmartPointer iter{ this }; iter && iter->Valid(); iter = iter->parentTypeInfo) {
					count += iter->variableCount;
				}
				return count;
			}

			[[nodiscard]] bool Valid() const noexcept { return linkedValid == LinkValidState::kLinkedValid; }
			struct UnlinkedNativeFunction
			{
			public:
				// members
				UnlinkedNativeFunction*    next;  // 00
				BSTSmartPointer<IFunction> func;  // 08
			};
			static_assert(sizeof(UnlinkedNativeFunction) == 0x10);

			struct UserFlagInfo
			{
			public:
				enum : std::uintptr_t
				{
					kSetOnObject = 1 << 0
				};

				[[nodiscard]] BSFixedString GetUserFlag() const;

				// members
				std::uintptr_t data;  // 0
			};
			static_assert(sizeof(UserFlagInfo) == 0x8);

			struct VariableInfo
			{
			public:
				// members
				BSFixedString name;   // 00
				TypeInfo      type;   // 08
				std::uint64_t unk10;  // 10 - Not sure what this is, maybe a hash
			};
			static_assert(sizeof(VariableInfo) == 0x18);

			struct InitialValueInfo
			{
			public:
				// members
				std::uint32_t variableIndex;  // 00
				std::uint32_t pad04;          // 04
				Variable      initialValue;   // 08
			};
			static_assert(sizeof(InitialValueInfo) == 0x18);

			struct PropertyInfo
			{
			public:
				// members
				BSFixedString    name;  // 00
				PropertyTypeInfo info;  // 08
			};
			static_assert(sizeof(PropertyInfo) == 0x48);

			struct GlobalFuncInfo
			{
			public:
				// members
				BSTSmartPointer<IFunction> func;  // 00
			};
			static_assert(sizeof(GlobalFuncInfo) == 0x8);

			struct MemberFuncInfo
			{
			public:
				// members
				BSTSmartPointer<IFunction> func;  // 00
			};
			static_assert(sizeof(MemberFuncInfo) == 0x8);

			struct NamedStateInfo
			{
			public:
				enum : std::uint32_t
				{
					kFuncCountMask = 0x1FF,
					kFuncOffsetShift = 9
				};

				struct Func
				{
				public:
					// members
					BSTSmartPointer<IFunction> func;  // 00
				};
				static_assert(sizeof(Func) == 0x8);

				[[nodiscard]] constexpr std::uint32_t GetNumFuncs() const noexcept { return memberFunctionCount; }
				Func*                                 GetFuncIter();
				[[nodiscard]] const Func*             GetFuncIter() const;

				// members
				BSFixedString name;                     // 00
				std::uint32_t memberFunctionCount: 9;   // 08 - 0
				std::uint32_t memberFunctionOffset: 9;  // 09 - 1
				std::uint32_t pad0C;                    // 0C
			};
			static_assert(sizeof(NamedStateInfo) == 0x10);

			~ObjectTypeInfo();

			const char*               GetName() const;
			ObjectTypeInfo*           GetParent();
			const ObjectTypeInfo*     GetParent() const;
			virtual TypeInfo::RawType GetRawType() const override;

			[[nodiscard]] constexpr bool IsLinked() const noexcept
			{
				switch (linkedValid) {
				case LinkValidState::kLinkedInvalid:
				case LinkValidState::kLinkedValid:
					return true;
				default:
					return false;
				}
			}

			UnlinkedNativeFunction*       GetUnlinkedFunctionIter();
			const UnlinkedNativeFunction* GetUnlinkedFunctionIter() const;

			[[nodiscard]] constexpr std::uint32_t GetNumUserFlags() const noexcept { return userFlagCount; }
			UserFlagInfo*                         GetUserFlagIter();
			const UserFlagInfo*                   GetUserFlagIter() const;

			[[nodiscard]] constexpr std::uint32_t GetNumVariables() const noexcept { return variableCount; }
			std::uint32_t                         GetTotalNumVariables() const;
			VariableInfo*                         GetVariableIter();
			const VariableInfo*                   GetVariableIter() const;

			[[nodiscard]] constexpr std::uint32_t GetNumInitalValues() const noexcept { return initialValueCount; }
			InitialValueInfo*                     GetInitialValueIter();
			const InitialValueInfo*               GetInitialValueIter() const;

			[[nodiscard]] constexpr std::uint32_t GetNumProperties() const noexcept { return propertyCount; }
			PropertyInfo*                         GetPropertyIter();
			const PropertyInfo*                   GetPropertyIter() const;

			[[nodiscard]] constexpr std::uint32_t GetNumGlobalFuncs() const noexcept { return staticFunctionCount; }
			GlobalFuncInfo*                       GetGlobalFuncIter();
			const GlobalFuncInfo*                 GetGlobalFuncIter() const;

			[[nodiscard]] constexpr std::uint32_t GetNumMemberFuncs() const noexcept { return emptyStateMemberFunctionCount; }
			MemberFuncInfo*                       GetMemberFuncIter();
			const MemberFuncInfo*                 GetMemberFuncIter() const;

			[[nodiscard]] constexpr std::uint32_t GetNumNamedStates() const noexcept { return namedStateCount; }
			NamedStateInfo*                       GetNamedStateIter();
			const NamedStateInfo*                 GetNamedStateIter() const;

			[[nodiscard]] const BSFixedString* GetInitialState() const;
			std::uint32_t                      GetPropertyIndex(const BSFixedString& a_name) const;
			[[nodiscard]] constexpr bool       HasPropertyGroups() const;

			// Variable indices below count the parents' variables first, as an object's variables array holds them.
			// a_validOnly: true answers only for a type linked valid, false for one linked with errors too.

			/**
			 * The name of variable a_index into a_name; false when there is no such variable.
			 */
			bool GetNameForVariable(BSFixedString& a_name, std::uint32_t a_index) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetNameForVariable);
				static REL::Relocation<func_t> func{ REL::RelocationID(1239215, 2314539) };  // VR: tested
				return func(this, a_name, a_index);
			}

			/**
			 * The index of the variable a_name, or 0xFFFFFFFF when the type has none of that name.
			 */
			[[nodiscard]] std::uint32_t GetVariableIndex(const BSFixedString& a_name) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariableIndex);
				static REL::Relocation<func_t> func{ REL::RelocationID(600208, 2314541) };  // VR: tested
				return func(this, a_name);
			}

			/**
			 * Whether variable a_index is const (a const property's backing variable).
			 */
			[[nodiscard]] bool GetVariableIsConst(std::uint32_t a_index, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariableIsConst);
				static REL::Relocation<func_t> func{ REL::RelocationID(806593, 2314522) };  // VR: tested
				return func(this, a_index, a_validOnly);
			}

			/**
			 * Fills a_map with each variable's name and index: the parents' too when a_includeParents is set. One entry
			 * per name: a script may declare a variable named like an ancestor's, and then only one of the two is in it.
			 */
			void GetVariableHash(BSTScrapHashMap<BSFixedString, std::uint32_t>& a_map, bool a_includeParents) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariableHash);
				static REL::Relocation<func_t> func{ REL::RelocationID(920988, 2314537) };  // VR: tested
				return func(this, a_map, a_includeParents);
			}

			/**
			 * The mask of the user flag a_flag (1 << its position in the type's flags), 0 when the type has none.
			 */
			[[nodiscard]] std::uint32_t GetUserFlagValue(const BSFixedString& a_flag, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetUserFlagValue);
				static REL::Relocation<func_t> func{ REL::RelocationID(156806, 2314516) };  // VR: tested
				return func(this, a_flag, a_validOnly);
			}

			/**
			 * The named state a_name of a linked type (the name compared without case), or null.
			 */
			[[nodiscard]] const NamedStateInfo* FindLinkedState(const char* a_name) const
			{
				using func_t = decltype(&ObjectTypeInfo::FindLinkedState);
				static REL::Relocation<func_t> func{ REL::RelocationID(1286858, 2314582) };  // VR: tested
				return func(this, a_name);
			}

			/**
			 * The global function a_name into a_function; false when the type has none. With a_validOnly clear, an
			 * unlinked type's native functions are searched too.
			 */
			bool GetStaticFunction(const BSFixedString& a_name, BSTSmartPointer<IFunction>& a_function, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetStaticFunction);
				static REL::Relocation<func_t> func{ REL::RelocationID(1442352, 2314530) };  // VR: tested
				return func(this, a_name, a_function, a_validOnly);
			}

			/**
			 * The member function a_name of state a_state (empty: the empty state) into a_function; false when there
			 * is none.
			 */
			bool GetStateFunction(const BSFixedString& a_state, const BSFixedString& a_name, BSTSmartPointer<IFunction>& a_function, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetStateFunction);
				static REL::Relocation<func_t> func{ REL::RelocationID(603174, 2314534) };  // VR: tested
				return func(this, a_state, a_name, a_function, a_validOnly);
			}

			// members
			BSFixedString                                name;                               // 10
			BSTSmartPointer<ObjectTypeInfo>              parentTypeInfo;                     // 18
			BSFixedString                                docString;                          // 20
			BSTArray<BSTSmartPointer<PropertyGroupInfo>> propertyGroups;                     // 28
			LinkValidState                               linkedValid: 2;                     // 40:00 - 0 or 1 -> data == UnlinkedNativeFunction*, 2 or 3 -> data == normal progression
			std::uint32_t                                isConst: 1;                         // 40:02
			std::uint32_t                                userFlagCount: 5;                   // 40:03
			std::uint32_t                                variableCount: 10;                  // 40:08
			std::uint32_t                                variableUserFlagCount: 6;           // 40:18
			std::uint32_t                                initialValueCount: 10;              // 44:00
			std::uint32_t                                propertyCount: 10;                  // 44:10
			std::uint32_t                                staticFunctionCount: 9;             // 44:20
			std::uint32_t                                emptyStateMemberFunctionCount: 11;  // 48:00
			std::uint32_t                                namedStateCount: 7;                 // 48:11
			std::uint32_t                                initialState: 7;                    // 48:18
			void*                                        data;                               // 50

		private:
			void Dtor();
		};

		static_assert(sizeof(ObjectTypeInfo) == 0x58);
	}
}
