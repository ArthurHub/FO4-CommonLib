#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStreamWriter.h"

namespace RE
{
	/**
	 * Writes numbers to a stream, with their bytes turned around if need be. Make it as a local object: it holds a
	 * reference on the writer until it goes out of scope.
	 */
	class __declspec(novtable) hkOArchive :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkOArchive };
		static constexpr auto VTABLE{ VTABLE::hkOArchive };

		explicit hkOArchive(hkStreamWriter* a_writer, bool a_byteSwap = false)
		{
			using func_t = hkOArchive* (*)(hkOArchive*, hkStreamWriter*, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(650732, 2259258) };  // VR: tested
			func(this, a_writer, a_byteSwap);
		}

		hkOArchive(const hkOArchive&) = delete;
		hkOArchive& operator=(const hkOArchive&) = delete;

		[[nodiscard]] bool IsOk() const { return writer && writer->IsOk(); }

		// members
		hkRefPtr<hkStreamWriter> writer;    // 10
		hkBool                   byteSwap;  // 18

	protected:
		hkOArchive() = default;  // for a derived class, whose own engine constructor does it all
	};
	static_assert(sizeof(hkOArchive) == 0x20);

	/**
	 * The visual debugger's stream to a client. It puts a buffer in front of a writer that has none.
	 */
	class __declspec(novtable) hkDisplaySerializeOStream :
		public hkOArchive  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplaySerializeOStream };
		static constexpr auto VTABLE{ VTABLE::hkDisplaySerializeOStream };

		explicit hkDisplaySerializeOStream(hkStreamWriter* a_writer)
		{
			using func_t = hkDisplaySerializeOStream* (*)(hkDisplaySerializeOStream*, hkStreamWriter*);
			static REL::Relocation<func_t> func{ REL::RelocationID(371904, 2266374) };  // VR: tested
			func(this, a_writer);
		}
	};
	static_assert(sizeof(hkDisplaySerializeOStream) == 0x20);
}
