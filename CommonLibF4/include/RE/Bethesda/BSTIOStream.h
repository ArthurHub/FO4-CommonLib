#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	/**
	 * What a BSTIOStream keeps of the file it reads or writes.
	 */
	class BSIOStreamTraits
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIOStreamTraits };

		// members
		void*         unk00;  // 00 - the engine's stream, reference counted
		bool          unk08;  // 08
		BSFixedString unk10;  // 10
	};
	static_assert(sizeof(BSIOStreamTraits) == 0x18);

	namespace BSTIOStream
	{
		/**
		 * An input stream over the file that Traits keeps.
		 */
		template <class Traits>
		class __declspec(novtable) TIStream :
			public Traits  // 08
		{
		public:
			virtual ~TIStream();  // 00
		};

		/**
		 * An output stream over the file that Traits keeps.
		 */
		template <class Traits>
		class __declspec(novtable) TOStream :
			public Traits  // 08
		{
		public:
			virtual ~TOStream();  // 00
		};
	}

	/**
	 * A TIStream of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSIStream :
		public BSTIOStream::TIStream<BSIOStreamTraits>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIStream };
		static constexpr auto VTABLE{ VTABLE::BSIStream };

		// override (BSTIOStream::TIStream<BSIOStreamTraits>)
		~BSIStream() override;  // 00
	};
	static_assert(sizeof(BSIStream) == 0x20);

	/**
	 * A TOStream of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSOStream :
		public BSTIOStream::TOStream<BSIOStreamTraits>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOStream };
		static constexpr auto VTABLE{ VTABLE::BSOStream };

		// override (BSTIOStream::TOStream<BSIOStreamTraits>)
		~BSOStream() override;  // 00
	};
	static_assert(sizeof(BSOStream) == 0x20);
}
