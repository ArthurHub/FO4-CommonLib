#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/IAIWorldLocationHandle.h"
#include "RE/Bethesda/IPackageData.h"

namespace RE
{
	class TESBoundObject;

	/**
	 * A IAIWorldLocationHandle of the engine's. It adds no fields to IAIWorldLocationHandle.
	 */
	class __declspec(novtable) IPackageDataAIWorldLocationHandle :
		public IAIWorldLocationHandle,  // 00
		public IPackageData             // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IPackageDataAIWorldLocationHandle };
		static constexpr auto VTABLE{ VTABLE::IPackageDataAIWorldLocationHandle };
	};
	static_assert(sizeof(IPackageDataAIWorldLocationHandle) == 0x10);

	/**
	 * A IPackageDataAIWorldLocationHandle of the engine's.
	 */
	class __declspec(novtable) BGSPackageDataLocationWrapper :
		public IPackageDataAIWorldLocationHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataLocationWrapper };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataLocationWrapper };

		// members
		PackageLocation* location;  // 10
	};
	static_assert(sizeof(BGSPackageDataLocationWrapper) == 0x18);

	/**
	 * A IPackageDataAIWorldLocationHandle of the engine's. It adds no fields to IPackageDataAIWorldLocationHandle.
	 */
	class __declspec(novtable) IAITarget :
		public IPackageDataAIWorldLocationHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IAITarget };
		static constexpr auto VTABLE{ VTABLE::IAITarget };

		// add
		virtual void GetRefOrContainer();  // 04 - PDB: BGSPackageDataRef::GetRefOrContainer(AITargetContext&)
		virtual void GetObjectA();         // 05 - PDB: BGSPackageDataRefOLD::GetObjectA(AITargetContext&)
		virtual void AITargetUnk_06();     // 06
		virtual void IsValidTarget();      // 07 - PDB: BGSPackageDataRefOLD::IsValidTarget(AITargetContext&,TESObjectREFR&)
		virtual void AITargetUnk_08();     // 08
		virtual void AITargetUnk_09();     // 09
		virtual void AITargetUnk_0A();     // 0A
		virtual void AITargetUnk_0B();     // 0B
	};
	static_assert(sizeof(IAITarget) == 0x10);

	/**
	 * A IAITarget of the engine's.
	 */
	class __declspec(novtable) ObjectListItem :
		public IAITarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ObjectListItem };
		static constexpr auto VTABLE{ VTABLE::ObjectListItem };

		// add
		virtual void ObjectListItemUnk_0C();  // 0C

		// members
		ObjectRefHandle ref;           // 10
		TESBoundObject* object;        // 18
		std::int32_t    count;         // 20
		std::uint32_t   acquireType;   // 24 - -1 for none
		float           sortDistance;  // 28
		float           radius;        // 2C
	};
	static_assert(sizeof(ObjectListItem) == 0x30);

	class PackageLocation;
	class PackageTarget;
	class TESFile;

	/**
	 * The engine's name and default globals that its package data templates take as arguments. Only declared: an
	 * instantiation's name needs them, nothing reads them here.
	 */
	extern const BSFixedString kPackageDataFloatTypeName;
	extern const BSFixedString kPackageDataIntTypeName;
	extern const BSFixedString kPackageDataLocationTypeName;
	extern const BSFixedString kPackageDataRefTypeName;
	extern const BSFixedString kPackageDataRef2TypeName;
	extern const BSFixedString kPackageDataTargetSelectorTypeName;
	extern const float         fPackageDataFloatDefault;
	extern const std::int32_t  iPackageDataIntDefault;

	/**
	 * A package data's interface T with the name its Load reads from the BNAM chunk. The name is a BSFixedString's
	 * pool entry with flags in its two low bits (Load keeps them; BGSPackageDataBool keeps its value in bit 1).
	 */
	template <class T>
	class __declspec(novtable) BGSNamedPackageData :
		public T  // 00
	{
	public:
		// members
		std::uintptr_t nameAndFlags;  // 08 after IPackageData, 10 after IAITarget or IPackageDataAIWorldLocationHandle
	};
	static_assert(sizeof(BGSNamedPackageData<IPackageData>) == 0x10);
	static_assert(sizeof(BGSNamedPackageData<IAITarget>) == 0x18);
	static_assert(sizeof(BGSNamedPackageData<IPackageDataAIWorldLocationHandle>) == 0x18);

	/**
	 * A named package data that holds one value of type T, read by InternalLoad from its own chunk. Name and
	 * Default are the engine's globals for the type's name and default value.
	 */
	template <class I, class T, const BSFixedString& Name, const T* Default>
	class __declspec(novtable) BGSPackageDataBasicTemplate :
		public BGSNamedPackageData<I>  // 00
	{
	public:
		// add
		virtual void InternalLoad(TESFile* a_file) = 0;  // the slot after I's

		// members
		T value;  // 10 after IPackageData, 18 after IAITarget
	};
	static_assert(sizeof(BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>) == 0x18);
	static_assert(sizeof(BGSPackageDataBasicTemplate<IPackageData, std::int32_t, kPackageDataIntTypeName, &iPackageDataIntDefault>) == 0x18);
	static_assert(sizeof(BGSPackageDataBasicTemplate<IAITarget, ObjectRefHandle, kPackageDataRefTypeName, nullptr>) == 0x20);

	/**
	 * A basic package data whose InternalLoad the template itself gives. It adds no member.
	 */
	template <class I, class T, const BSFixedString& Name, const T* Default>
	class __declspec(novtable) BGSPackageDataSaveableTemplate :
		public BGSPackageDataBasicTemplate<I, T, Name, Default>  // 00
	{
	public:
	};
	static_assert(sizeof(BGSPackageDataSaveableTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>) == 0x18);
	static_assert(sizeof(BGSPackageDataSaveableTemplate<IPackageData, std::int32_t, kPackageDataIntTypeName, &iPackageDataIntDefault>) == 0x18);

	/**
	 * A named package data that owns one T it allocates in its constructor, read by InternalLoad.
	 */
	template <class I, class T, const BSFixedString& Name>
	class __declspec(novtable) BGSPackageDataPointerTemplate :
		public BGSNamedPackageData<I>  // 00
	{
	public:
		// add
		virtual void InternalLoad(TESFile* a_file) = 0;  // the slot after I's

		// members
		T* value;  // 10 after IPackageData, 18 after IAITarget or IPackageDataAIWorldLocationHandle
	};
	static_assert(sizeof(BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>) == 0x18);
	static_assert(sizeof(BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>) == 0x20);
	static_assert(sizeof(BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>) == 0x20);

	/**
	 * A BGSNamedPackageData of the engine's. It adds no fields to BGSNamedPackageData<IPackageData>.
	 */
	class __declspec(novtable) BGSPackageDataBool :
		public BGSNamedPackageData<IPackageData>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataBool };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataBool };
	};
	static_assert(sizeof(BGSPackageDataBool) == 0x10);

	/**
	 * A BGSPackageDataSaveableTemplate of the engine's. It adds no fields to BGSPackageDataSaveableTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>.
	 */
	class __declspec(novtable) BGSPackageDataFloat :
		public BGSPackageDataSaveableTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataFloat };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataFloat };
	};
	static_assert(sizeof(BGSPackageDataFloat) == 0x18);

	/**
	 * A BGSPackageDataSaveableTemplate of the engine's. It adds no fields to BGSPackageDataSaveableTemplate<IPackageData, std::int32_t, kPackageDataIntTypeName, &iPackageDataIntDefault>.
	 */
	class __declspec(novtable) BGSPackageDataInt :
		public BGSPackageDataSaveableTemplate<IPackageData, std::int32_t, kPackageDataIntTypeName, &iPackageDataIntDefault>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataInt };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataInt };
	};
	static_assert(sizeof(BGSPackageDataInt) == 0x18);

	/**
	 * A BGSPackageDataPointerTemplate of the engine's. It adds no fields to BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>.
	 */
	class __declspec(novtable) BGSPackageDataLocation :
		public BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataLocation };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataLocation };
	};
	static_assert(sizeof(BGSPackageDataLocation) == 0x20);

	/**
	 * A BGSNamedPackageData of the engine's.
	 */
	class __declspec(novtable) BGSPackageDataObjectList :
		public BGSNamedPackageData<IAITarget>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataObjectList };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataObjectList };

		// members
		void*        iterInterface;  // 18 - the list itself
		std::uint8_t items[0x18];    // 20 - a BSTArray of ObjectListItems
		float        radius;         // 38 - of the place around the first item; 0 takes the game setting's and the actor's
	};
	static_assert(sizeof(BGSPackageDataObjectList) == 0x40);

	/**
	 * A BGSPackageDataPointerTemplate of the engine's. It adds no fields to BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>.
	 */
	class __declspec(novtable) BGSPackageDataRef :
		public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataRef };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataRef };
	};
	static_assert(sizeof(BGSPackageDataRef) == 0x20);

	/**
	 * A BGSPackageDataBasicTemplate of the engine's. It adds no fields to BGSPackageDataBasicTemplate<IAITarget, ObjectRefHandle, kPackageDataRefTypeName, nullptr>.
	 */
	class __declspec(novtable) BGSPackageDataRefOLD :
		public BGSPackageDataBasicTemplate<IAITarget, ObjectRefHandle, kPackageDataRefTypeName, nullptr>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataRefOLD };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataRefOLD };
	};
	static_assert(sizeof(BGSPackageDataRefOLD) == 0x20);

	/**
	 * A BGSPackageDataPointerTemplate of the engine's. It adds no fields to BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>.
	 */
	class __declspec(novtable) BGSPackageDataTargetSelector :
		public BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataTargetSelector };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataTargetSelector };
	};
	static_assert(sizeof(BGSPackageDataTargetSelector) == 0x18);

	/**
	 * A BGSNamedPackageData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSPackageDataTopic :
		public BGSNamedPackageData<IPackageData>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataTopic };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataTopic };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BGSPackageDataTopic) == 0x18);
}
