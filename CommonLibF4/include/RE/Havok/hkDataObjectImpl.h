#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkClass.h"
#include "RE/Havok/hkTypeManager.h"

namespace RE
{
	class hkDataClassImpl;
	class hkDataObjectImpl;
	class hkDataWorld;

	// a member of a tagged-data object: the game passes a pointer to its member record
	struct _hkDataObject_MemberHandle;

	/**
	 * A run of numbers in memory with a fixed step, as hkDataArrayImpl::AsStridedBasicArray fills it: `size` elements of
	 * `tupleSize` values of `type`, `stride` bytes apart.
	 */
	struct hkStridedBasicArray
	{
	public:
		// members
		hkEnum<hkClassMember::Type, std::int32_t> type;       // 00
		std::int32_t                              tupleSize;  // 04
		void*                                     data;       // 08
		std::int32_t                              size;       // 10
		std::int32_t                              stride;     // 14
	};
	static_assert(sizeof(hkStridedBasicArray) == 0x18);

	/**
	 * What a tagged-data class says about one of its members. 0x20: hkDataClassImpl::GetAllMemberInfo steps by it.
	 */
	struct hkDataClass_MemberInfo
	{
	public:
		// members
		const char*                name;          // 00
		hkDataClassImpl*           owner;         // 08 - the class asked, or its parent that has the member; nullptr from an object
		const hkTypeManager::Type* type;          // 10
		const void*                defaultValue;  // 18
	};
	static_assert(sizeof(hkDataClass_MemberInfo) == 0x20);

	/**
	 * A tagged-data class as hkDataWorld's functions take it: a pointer to its implementation. The type here doesn't
	 * touch the implementation's reference count.
	 */
	class hkDataClass
	{
	public:
		/**
		 * What hkDataWorld::NewClass makes a class from.
		 */
		struct Cinfo
		{
		public:
			struct Member
			{
			public:
				// members
				const char*                name;   // 00
				const hkTypeManager::Type* type;   // 08
				std::uint64_t              unk10;  // 10
			};
			static_assert(sizeof(Member) == 0x18);

			// members
			const char*         name;     // 00
			std::int32_t        version;  // 08
			const char*         parent;   // 10 - the parent's name, or nullptr
			hkArrayBase<Member> members;  // 18
		};
		static_assert(sizeof(Cinfo) == 0x28);

		// members
		hkDataClassImpl* impl;  // 00
	};
	static_assert(sizeof(hkDataClass) == 0x8);

	/**
	 * A tagged-data object as hkDataWorld's functions take and return it: a pointer to its implementation. A function
	 * that returns one has added a reference for the caller; the type here doesn't drop it.
	 */
	class hkDataObject
	{
	public:
		// members
		hkDataObjectImpl* impl;  // 00
	};
	static_assert(sizeof(hkDataObject) == 0x8);

	/**
	 * What identifies a tagged-data object in its world. In a native world: the object's memory and its class, which is
	 * nullptr when the object has a vtable. Elsewhere: the implementation and nullptr.
	 */
	struct hkDataObject_Handle
	{
	public:
		// members
		void*          object;  // 00
		const hkClass* klass;   // 08
	};
	static_assert(sizeof(hkDataObject_Handle) == 0x10);

	/**
	 * One member of one tagged-data object, as hkDataObjectImpl::AccessByName gives it back: the object and the member.
	 * 0x10: StructArrayImplementation::Object's AccessByName writes both qwords of it on all four runtimes.
	 */
	struct hkDataObject_Value
	{
	public:
		// members
		hkDataObjectImpl*           impl;    // 00
		_hkDataObject_MemberHandle* handle;  // 08
	};
	static_assert(sizeof(hkDataObject_Value) == 0x10);

	/**
	 * The reference count Havok's tagged-data objects share: a vtable and the count. 0x10 on every runtime by its own
	 * deleting destructor's Havok sized delete.
	 */
	class __declspec(novtable) hkDataRefCounted
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataRefCounted };
		static constexpr auto VTABLE{ VTABLE::hkDataRefCounted };

		// add
		virtual ~hkDataRefCounted();  // 00

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(hkDataRefCounted) == 0x10);

	/**
	 * The interface of a tagged-data array. It adds no fields to hkDataRefCounted (0x10 by its own Havok sized delete).
	 */
	class __declspec(novtable) hkDataArrayImpl :
		public hkDataRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataArrayImpl };
		static constexpr auto VTABLE{ VTABLE::hkDataArrayImpl };

		// add
		virtual const hkTypeManager::Type* GetType();                                                   // 01 - the elements' type
		virtual void                       Clear();                                                     // 02
		virtual void                       Reserve(std::int32_t a_count);                               // 03
		virtual void                       SetSize(std::int32_t a_count);                               // 04
		virtual std::int32_t               GetSize();                                                   // 05
		virtual hkDataClassImpl*           GetClass();                                                  // 06 - nullptr when the elements are no objects
		virtual hkDataWorld*               GetWorld();                                                  // 07
		virtual hkResult                   AsStridedBasicArray(hkStridedBasicArray& a_result);          // 08 - fails for strings, objects and arrays
		virtual std::int32_t               GetUnderlyingIntegerSize();                                  // 09
		virtual hkDataArrayImpl*           SwizzleObjectMember(const char* a_name);                     // 0A - one member of every element, as an array
		virtual const float*               AsVec(std::int32_t a_index);                                 // 0B
		virtual void                       SetVec(std::int32_t a_index, const float* a_values);         // 0C
		virtual const char*                AsString(std::int32_t a_index);                              // 0D
		virtual void                       SetString(std::int32_t a_index, const char* a_value);        // 0E
		virtual float                      AsReal(std::int32_t a_index);                                // 0F
		virtual void                       SetReal(std::int32_t a_index, float a_value);                // 10
		virtual std::int32_t               AsInt(std::int32_t a_index);                                 // 11
		virtual void                       SetInt(std::int32_t a_index, std::int32_t a_value);          // 12
		virtual std::int64_t               AsInt64(std::int32_t a_index);                               // 13
		virtual void                       SetInt64(std::int32_t a_index, std::int64_t a_value);        // 14
		virtual hkDataObjectImpl*          AsObject(std::int32_t a_index);                              // 15
		virtual void                       SetObject(std::int32_t a_index, hkDataObjectImpl* a_value);  // 16
		virtual hkDataArrayImpl*           AsArray(std::int32_t a_index);                               // 17
		virtual void                       SetArray(std::int32_t a_index, hkDataArrayImpl* a_value);    // 18
		virtual hkHalf                     AsHalf(std::int32_t a_index);                                // 19
		virtual void                       SetHalf(std::int32_t a_index, hkHalf a_value);               // 1A
		virtual void                       SetAll(hkBool* a_bool, std::int32_t a_number);               // 26 - result unproven (void kept)
		virtual void                       SetAll(const char* a_name, std::int32_t a_number);           // 25 - result unproven (void kept)
		virtual void                       SetAll(std::int8_t* a_int8_t, std::int32_t a_number);        // 24 - result unproven (void kept)
		virtual void                       SetAll(std::uint8_t* a_byte, std::int32_t a_number);         // 23 - result unproven (void kept)
		virtual void                       SetAll(std::int16_t* a_number1, std::int32_t a_number2);     // 22 - result unproven (void kept)
		virtual void                       SetAll(std::uint16_t* a_number1, std::int32_t a_number2);    // 21 - result unproven (void kept)
		virtual void                       SetAll(std::int32_t* a_number1, std::int32_t a_number2);     // 20 - result unproven (void kept)
		virtual void                       SetAll(std::uint32_t* a_number1, std::int32_t a_number2);    // 1F - result unproven (void kept)
		virtual void                       SetAll(std::int64_t* a_number1, std::int32_t a_number2);     // 1E - result unproven (void kept)
		virtual void                       SetAll(std::uint64_t* a_number1, std::int32_t a_number2);    // 1D - result unproven (void kept)
		virtual void                       SetAll(float* a_value, std::int32_t a_number);               // 1C - result unproven (void kept)
		virtual void                       SetAll(hkHalf* a_half, std::int32_t a_number);               // 1B - result unproven (void kept)
	};
	static_assert(sizeof(hkDataArrayImpl) == 0x10);

	/**
	 * A tagged-data array of T values: the values in an hkArray at 0x10, freed through the allocator of the object at
	 * 0x20 (its destructor reads +0x18 of it). It adds no virtual function; 0x30 for every T by its own Havok sized delete.
	 */
	template <class T>
	class __declspec(novtable) BasicArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		// members
		hkArrayBase<T> values;      // 10
		void*          unk20;       // 20
		std::uint8_t   unk28[0x8];  // 28
	};
	static_assert(sizeof(BasicArrayImplementation<std::uint8_t>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<float>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<char*>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<hkDataArrayImpl*>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<hkDataObjectImpl*>) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<hkDataArrayImpl*>.
	 */
	struct __declspec(novtable) ArrayArrayImplementation :
		public BasicArrayImplementation<hkDataArrayImpl*>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrayArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::ArrayArrayImplementation };
	};
	static_assert(sizeof(ArrayArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<std::uint8_t>.
	 */
	struct __declspec(novtable) ByteArrayImplementation :
		public BasicArrayImplementation<std::uint8_t>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ByteArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::ByteArrayImplementation };
	};
	static_assert(sizeof(ByteArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<char*>.
	 */
	struct __declspec(novtable) CstringArrayImplementation :
		public BasicArrayImplementation<char*>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CstringArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::CstringArrayImplementation };
	};
	static_assert(sizeof(CstringArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<hkDataObjectImpl*>.
	 */
	struct __declspec(novtable) PointerArrayImplementation :
		public BasicArrayImplementation<hkDataObjectImpl*>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PointerArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::PointerArrayImplementation };
	};
	static_assert(sizeof(PointerArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<float>.
	 */
	struct __declspec(novtable) RealArrayImplementation :
		public BasicArrayImplementation<float>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RealArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::RealArrayImplementation };
	};
	static_assert(sizeof(RealArrayImplementation) == 0x30);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) ArrayOfTuplesImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrayOfTuplesImplementation };
		static constexpr auto VTABLE{ VTABLE::ArrayOfTuplesImplementation };
		struct View;

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(ArrayOfTuplesImplementation) == 0x30);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) RealArrayView :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RealArrayView };
		static constexpr auto VTABLE{ VTABLE::RealArrayView };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(RealArrayView) == 0x28);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) StructArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StructArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::StructArrayImplementation };

		class Object;

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(StructArrayImplementation) == 0x40);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) VariableIntArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VariableIntArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::VariableIntArrayImplementation };

		// add
		virtual void Unk_27();  // 27

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(VariableIntArrayImplementation) == 0x48);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) VecArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VecArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::VecArrayImplementation };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(VecArrayImplementation) == 0x30);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataArrayNative :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataArrayNative };
		static constexpr auto VTABLE{ VTABLE::hkDataArrayNative };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkDataArrayNative) == 0x50);

	/**
	 * A hkDataRefCounted of the engine's. It adds no fields to hkDataRefCounted.
	 */
	class __declspec(novtable) hkDataClassImpl :
		public hkDataRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataClassImpl };
		static constexpr auto VTABLE{ VTABLE::hkDataClassImpl };

		// add
		virtual hkDataWorld*     GetWorld();                                                                     // 01
		virtual const char*      GetName();                                                                      // 02
		virtual std::int32_t     GetVersion();                                                                   // 03
		virtual hkDataClassImpl* GetParent();                                                                    // 04
		virtual hkBool           IsSuperClass(hkDataClassImpl* a_class);                                         // 05
		virtual std::int32_t     GetNumDeclaredMembers();                                                        // 06
		virtual void             GetDeclaredMemberInfo(std::int32_t a_index, hkDataClass_MemberInfo& a_result);  // 07
		virtual std::int32_t     GetDeclaredMemberIndexByName(const char* a_name);                               // 08 - -1 when there is none
		virtual std::int32_t     GetNumMembers();                                                                // 09 - with the parents' members
		virtual void             GetMemberInfo(std::int32_t a_index, hkDataClass_MemberInfo& a_result);          // 0A
		virtual std::int32_t     GetMemberIndexByName(const char* a_name);                                       // 0B - -1 when there is none
		virtual void             GetAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo>& a_result);                // 0C - the array must have GetNumMembers() elements
	};
	static_assert(sizeof(hkDataClassImpl) == 0x10);

	/**
	 * A hkDataClassImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataClassDict :
		public hkDataClassImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataClassDict };
		static constexpr auto VTABLE{ VTABLE::hkDataClassDict };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hkDataClassDict) == 0x60);

	/**
	 * A hkDataClassImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataClassNative :
		public hkDataClassImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataClassNative };
		static constexpr auto VTABLE{ VTABLE::hkDataClassNative };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkDataClassNative) == 0x20);

	/**
	 * A hkDataRefCounted of the engine's. It adds no fields to hkDataRefCounted.
	 */
	class __declspec(novtable) hkDataObjectImpl :
		public hkDataRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataObjectImpl };
		static constexpr auto VTABLE{ VTABLE::hkDataObjectImpl };

		// add
		virtual hkDataObject_Handle GetHandle();                                                        // 01
		virtual hkDataClassImpl*    GetClass();                                                         // 02
		virtual hkDataObject_Value  AccessByName(const char* a_name);                                   // 03
		virtual hkBool32            HasMember(const char* a_name);                                      // 04
		virtual std::int32_t        GetMemberIterator();                                                // 05
		virtual hkBool32            IsValid(std::int32_t a_iterator);                                   // 06
		virtual std::int32_t        GetNextMember(std::int32_t a_iterator);                             // 07
		virtual const char*         GetMemberName(std::int32_t a_iterator);                             // 08
		virtual hkDataObject_Value  GetMemberValue(std::int32_t a_iterator);                            // 09
		virtual hkDataArrayImpl*    AsArray(_hkDataObject_MemberHandle* a_handle);                      // 0A
		virtual const char*         AsString(_hkDataObject_MemberHandle* a_handle);                     // 0B
		virtual std::int64_t        AsInt(_hkDataObject_MemberHandle* a_handle);                        // 0C
		virtual hkDataObjectImpl*   AsObject(_hkDataObject_MemberHandle* a_handle);                     // 0D
		virtual const float*        AsVec(_hkDataObject_MemberHandle* a_handle, std::int32_t a_count);  // 0E
		virtual float               AsReal(_hkDataObject_MemberHandle* a_handle);                       // 0F
		// MSVC lays a name's overloaded virtuals out in the reverse of their declared order: declared from the
		// highest slot down, each call reaches the game's slot
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, const hkDataObject_Value& a_value);            // 18
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, hkDataObjectImpl* a_value);                    // 17
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, hkDataArrayImpl* a_value);                     // 16
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, const char* a_value);                          // 15
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, float a_value);                                // 14
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, hkHalf a_value);                               // 13
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, const float* a_values, std::int32_t a_count);  // 12
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, std::int32_t a_value);                         // 11
		virtual void     Assign(_hkDataObject_MemberHandle* a_handle, std::int64_t a_value);                         // 10
		virtual void     GetMemberInfo(_hkDataObject_MemberHandle* a_handle, hkDataClass_MemberInfo& a_result);      // 19
		virtual hkBool32 IsSet(_hkDataObject_MemberHandle* a_handle);                                                // 1A
		virtual hkBool32 CreatedDuringPatching();                                                                    // 1B
		virtual void     Destroy();                                                                                  // 1C
		virtual void     DestroyMember(const char* a_name);                                                          // 1D
		virtual void     GetAllMemberHandles(hkArrayBase<_hkDataObject_MemberHandle*>& a_result);                    // 1E
	};
	static_assert(sizeof(hkDataObjectImpl) == 0x10);

	/**
	 * A hkDataObjectImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataObjectDict :
		public hkDataObjectImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataObjectDict };
		static constexpr auto VTABLE{ VTABLE::hkDataObjectDict };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkDataObjectDict) == 0x30);

	/**
	 * A hkDataObjectImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataObjectNative :
		public hkDataObjectImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataObjectNative };
		static constexpr auto VTABLE{ VTABLE::hkDataObjectNative };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkDataObjectNative) == 0x30);

	/**
	 * One element of a StructArrayImplementation as a tagged-data object. The array's slot 15 makes one on the Havok heap
	 * (0x20, with the array and the index); each member access goes to the array's column of that member at the index.
	 */
	class __declspec(novtable) StructArrayImplementation::Object :
		public hkDataObjectImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StructArrayImplementation__Object };
		static constexpr auto VTABLE{ VTABLE::StructArrayImplementation__Object };

		// override (hkDataObjectImpl)
		hkDataObject_Value AccessByName(const char* a_name) override;                                   // 03
		hkBool32           HasMember(const char* a_name) override;                                      // 04
		hkDataArrayImpl*   AsArray(_hkDataObject_MemberHandle* a_handle) override;                      // 0A
		const char*        AsString(_hkDataObject_MemberHandle* a_handle) override;                     // 0B
		std::int64_t       AsInt(_hkDataObject_MemberHandle* a_handle) override;                        // 0C
		const float*       AsVec(_hkDataObject_MemberHandle* a_handle, std::int32_t a_count) override;  // 0E
		float              AsReal(_hkDataObject_MemberHandle* a_handle) override;                       // 0F

		// add
		/**
		 * The array's interned copy of a_name, written to a_result (the game returns it as a one-pointer class through
		 * the hidden result place); HasMember compares member names with it.
		 */
		virtual const char** Intern(const char** a_result, const char* a_name);  // 1F
		virtual void         Unk_20();                                           // 20
		virtual hkHalf       AsHalf(_hkDataObject_MemberHandle* a_handle);       // 21

		// MSVC groups a name's new virtuals at its first declaration in the class, in reverse declared order, so the
		// two new Assigns come first, from the highest slot down; the overrides keep hkDataObjectImpl's slots
		virtual void Assign(_hkDataObject_MemberHandle* a_handle, std::int8_t a_value);                                   // 23
		virtual void Assign(_hkDataObject_MemberHandle* a_handle, std::int16_t a_value);                                  // 22
		void         Assign(_hkDataObject_MemberHandle* a_handle, const hkDataObject_Value& a_value) override;            // 18
		void         Assign(_hkDataObject_MemberHandle* a_handle, hkDataObjectImpl* a_value) override;                    // 17
		void         Assign(_hkDataObject_MemberHandle* a_handle, hkDataArrayImpl* a_value) override;                     // 16
		void         Assign(_hkDataObject_MemberHandle* a_handle, const char* a_value) override;                          // 15
		void         Assign(_hkDataObject_MemberHandle* a_handle, float a_value) override;                                // 14
		void         Assign(_hkDataObject_MemberHandle* a_handle, const float* a_values, std::int32_t a_count) override;  // 12
		void         Assign(_hkDataObject_MemberHandle* a_handle, std::int32_t a_value) override;                         // 11
		void         Assign(_hkDataObject_MemberHandle* a_handle, std::int64_t a_value) override;                         // 10

		// members
		StructArrayImplementation* owner;  // 10
		std::int32_t               index;  // 18
	};
	static_assert(sizeof(StructArrayImplementation::Object) == 0x20);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) ArrayOfTuplesImplementation::View :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrayOfTuplesImplementation__View };
		static constexpr auto VTABLE{ VTABLE::ArrayOfTuplesImplementation__View };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(ArrayOfTuplesImplementation::View) == 0x20);
}
