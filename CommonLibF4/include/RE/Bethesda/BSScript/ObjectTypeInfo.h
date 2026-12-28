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
		class ErrorLogger;
		class IFunction;
		class IComplexType;
		class PropertyGroupInfo;

		namespace Internal
		{
			class LinkedType;
		}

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

			// Where MergePropertyGroupsImpl puts the parents' groups.
			enum class ParentTraversalOrder : std::uint32_t
			{
				kParentsFirst = 0,
				kThisOnly = 1,
				kParentsLast = 2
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

			// a_validOnly set: these find nothing on a type that isn't linked valid; clear: a type linked invalid is
			// searched too

			/**
			 * The type of the variable a_name (its VariableInfo's), or an empty TypeInfo when the type has none of that
			 * name. Searches this type's own variables only.
			 */
			[[nodiscard]] TypeInfo GetVariable(const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariable);
				static REL::Relocation<func_t> func{ REL::RelocationID(49514, 2314519) };  // VR: tested
				return func(this, a_name, a_validOnly);
			}

			/**
			 * Variable a_index, counting the parents' variables first (the index GetVariableIndex gives), or null.
			 */
			[[nodiscard]] const VariableInfo* GetVariableFromIndex(std::uint32_t a_index) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariableFromIndex);
				static REL::Relocation<func_t> func{ REL::RelocationID(260814, 2314549) };  // VR: tested
				return func(this, a_index);
			}

			/**
			 * Fills a_names with the names of every variable, the parents' first, in index order.
			 */
			void GetVariableNameArray(BSScrapArray<BSFixedString>& a_names) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariableNameArray);
				static REL::Relocation<func_t> func{ REL::RelocationID(295636, 2314538) };  // VR: tested
				return func(this, a_names);
			}

			/**
			 * The initial value of the variable a_name into a_value; false when the type has no such variable.
			 */
			bool GetVariableInitialValue(const BSFixedString& a_name, Variable& a_value, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariableInitialValue);
				static REL::Relocation<func_t> func{ REL::VariantID(1058519, 2314524, 0x26C1E80) };  // VR: tested
				return func(this, a_name, a_value, a_validOnly);
			}

			/**
			 * The user flags of the variable a_name (a mask of GetUserFlagValue's), 0 when it has none or there is no
			 * such variable. Own variables only.
			 */
			[[nodiscard]] std::uint32_t GetVariableUserFlags(const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::GetVariableUserFlags);
				static REL::Relocation<func_t> func{ REL::RelocationID(395040, 2314520) };  // VR: checked
				return func(this, a_name, a_validOnly);
			}

			/**
			 * Whether the type declares a variable a_name itself (not its parents).
			 */
			[[nodiscard]] bool HasVariable(const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::HasVariable);
				static REL::Relocation<func_t> func{ REL::VariantID(63372, 2314517, 0x26C19A0) };  // VR: tested
				return func(this, a_name, a_validOnly);
			}

			/**
			 * Whether the type or one of its parents declares a variable a_name.
			 */
			[[nodiscard]] bool HasVariableRecurse(const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::HasVariableRecurse);
				static REL::Relocation<func_t> func{ REL::RelocationID(1552543, 2314518) };  // VR: tested
				return func(this, a_name, a_validOnly);
			}

			/**
			 * Whether the type declares a property a_name itself.
			 */
			[[nodiscard]] bool HasProperty(const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::HasProperty);
				static REL::Relocation<func_t> func{ REL::RelocationID(340065, 2314526) };  // VR: tested
				return func(this, a_name, a_validOnly);
			}

			/**
			 * Whether the type has a global function a_name.
			 */
			[[nodiscard]] bool HasStaticFunction(const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::HasStaticFunction);
				static REL::Relocation<func_t> func{ REL::VariantID(1190143, 2314529, 0x26C2220) };  // VR: tested
				return func(this, a_name, a_validOnly);
			}

			/**
			 * Whether the type has a named state a_name.
			 */
			[[nodiscard]] bool HasState(const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::HasState);
				static REL::Relocation<func_t> func{ REL::VariantID(975962, 2314532, 0x26C2540) };  // VR: tested
				return func(this, a_name, a_validOnly);
			}

			/**
			 * Whether state a_state has a member function a_name; the empty state is BSFixedString{ "" } (the pooled
			 * empty string). A null a_state is looked up as a named state: on a type with named states the game's
			 * _stricmp(nullptr) then fails fast.
			 */
			[[nodiscard]] bool HasStateFunction(const BSFixedString& a_state, const BSFixedString& a_name, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::HasStateFunction);
				static REL::Relocation<func_t> func{ REL::VariantID(882801, 2314533, 0x26C25B0) };  // VR: tested
				return func(this, a_state, a_name, a_validOnly);
			}

			/**
			 * Whether the property a_property carries the user flag a_flag.
			 */
			[[nodiscard]] bool PropertyHasUserFlag(const BSFixedString& a_property, const BSFixedString& a_flag, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::PropertyHasUserFlag);
				static REL::Relocation<func_t> func{ REL::VariantID(937803, 2314528, 0x26C2130) };  // VR: tested
				return func(this, a_property, a_flag, a_validOnly);
			}

			/**
			 * Whether the property group a_group carries the user flag a_flag; a group the type lacks is looked for in
			 * its parents.
			 */
			[[nodiscard]] bool PropertyGroupHasUserFlag(const BSFixedString& a_group, const BSFixedString& a_flag, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::PropertyGroupHasUserFlag);
				static REL::Relocation<func_t> func{ REL::RelocationID(666035, 2314543) };  // VR: tested
				return func(this, a_group, a_flag, a_validOnly);
			}

			/**
			 * Whether the variable a_variable carries the user flag a_flag. With a_validOnly it is false for a type that is only
			 * partly linked.
			 */
			[[nodiscard]] bool VariableHasUserFlag(const BSFixedString& a_variable, const BSFixedString& a_flag, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::VariableHasUserFlag);
				static REL::Relocation<func_t> func{ REL::VariantID(979020, 2314523, 0x26C1DD0) };  // VR: verified
				return func(this, a_variable, a_flag, a_validOnly);
			}

			/**
			 * Whether the member function a_name of state a_state (GetStateFunction's) carries the user flag a_flag.
			 */
			[[nodiscard]] bool StateFunctionHasUserFlag(const BSFixedString& a_state, const BSFixedString& a_name, const BSFixedString& a_flag, bool a_validOnly) const
			{
				using func_t = decltype(&ObjectTypeInfo::StateFunctionHasUserFlag);
				static REL::Relocation<func_t> func{ REL::VariantID(669055, 2314535, 0x26C28D0) };  // VR: tested
				return func(this, a_state, a_name, a_flag, a_validOnly);
			}

			/**
			 * Releases a linked type's data (its variables, properties, functions and states); the linker runs it before
			 * it loads the type again, the destructor at the end. With a_forReload the native functions stay
			 * (IFunction::GetIsNative).
			 */
			void Clear(bool a_forReload)
			{
				using func_t = decltype(&ObjectTypeInfo::Clear);
				static REL::Relocation<func_t> func{ REL::RelocationID(40343, 2314544) };  // VR: checked
				return func(this, a_forReload);
			}

			/**
			 * Copies the initial values of a type linked valid, its parents' first, into a_variables, an object's
			 * variables array (GetTotalNumVariables() of them).
			 */
			void ConstructObjectMemberVars(Variable* a_variables) const
			{
				using func_t = decltype(&ObjectTypeInfo::ConstructObjectMemberVars);
				static REL::Relocation<func_t> func{ REL::RelocationID(1411566, 2314540) };  // VR: tested
				return func(this, a_variables);
			}

			/**
			 * The linker's last step: fills the type from a_linked. False, with an error in a_log, for a type that is
			 * linked already.
			 */
			bool CopyFromLinkedData(Internal::LinkedType& a_linked, ErrorLogger& a_log)
			{
				using func_t = decltype(&ObjectTypeInfo::CopyFromLinkedData);
				static REL::Relocation<func_t> func{ REL::RelocationID(210398, 2314545) };  // VR: checked
				return func(this, a_linked, a_log);
			}

			/**
			 * Empties a_groups, then merges the type's property groups into it in a_order (MergePropertyGroupsImpl).
			 */
			void MergePropertyGroups(BSTArray<BSTSmartPointer<PropertyGroupInfo>>& a_groups, ParentTraversalOrder a_order) const
			{
				using func_t = decltype(&ObjectTypeInfo::MergePropertyGroups);
				static REL::Relocation<func_t> func{ REL::RelocationID(1463971, 2314542) };  // VR: checked
				return func(this, a_groups, a_order);
			}

			/**
			 * Merges the type's property groups into a_groups (groups of one name become one); the parent's go before
			 * (kParentsFirst) or after (kParentsLast) them, or not at all (kThisOnly).
			 */
			void MergePropertyGroupsImpl(BSTArray<BSTSmartPointer<PropertyGroupInfo>>& a_groups, ParentTraversalOrder a_order) const
			{
				using func_t = decltype(&ObjectTypeInfo::MergePropertyGroupsImpl);
				static REL::Relocation<func_t> func{ REL::RelocationID(1100223, 2314547) };  // VR: checked
				return func(this, a_groups, a_order);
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
