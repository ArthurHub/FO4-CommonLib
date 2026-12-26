#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkError :
		public hkReferencedObject,   // 00
		public hkSingleton<hkError>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkError };
		static constexpr auto VTABLE{ VTABLE::hkError };

		enum class MessageType : std::int32_t
		{
			kReport = 0,
			kWarning = 1,
			kAssert = 2,
			kError = 3,
			kNone = 4
		};

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
	};
	static_assert(sizeof(hkError) == 0x10);

	/**
	 * A hkError of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HavokError :
		public hkError  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HavokError };
		static constexpr auto VTABLE{ VTABLE::HavokError };

		// add
		virtual void Unk_0C();  // 0C - HavokError::disableReport
		virtual void Unk_0D();  // 0D
		virtual void Unk_0E();  // 0E - HavokError::assertMessage
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11
		virtual void Unk_12();  // 12
		virtual void Unk_13();  // 13 - HavokError::hkGetFileBaseName

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(HavokError) == 0x30);

	/**
	 * A hkError of the engine's.
	 */
	class __declspec(novtable) hkDefaultError :
		public hkError  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDefaultError };
		static constexpr auto VTABLE{ VTABLE::hkDefaultError };

		using ReportFunction = void(const char* a_message, void* a_object);

		// add
		virtual void Unk_0C();  // 0C

		// members
		hkPointerMap<std::int32_t, std::int32_t> disabledIds;          // 10
		hkArray<std::int32_t>                    sectionIds;           // 20
		ReportFunction*                          errorFunction;        // 30
		void*                                    errorObject;          // 38 - the function's second argument
		MessageType                              minimumMessageLevel;  // 40
		std::uint32_t                            pad44;                // 44
	};
	static_assert(sizeof(hkDefaultError) == 0x48);
}
