#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkLocalArray.h"

namespace RE
{
	/**
	 * A bit field's 32-bit words, the first holding bits 0 to 31, and how many bits there are.
	 */
	template <class T>
	class hkBitFieldStorage
	{
	public:
		[[nodiscard]] std::int32_t GetSize() const noexcept { return numBits; }
		[[nodiscard]] std::int32_t GetFirstWord() const noexcept { return 0; }

		void Resize([[maybe_unused]] std::int32_t a_startBit, std::int32_t a_numBits, std::uint32_t a_fill)
		{
			words.resize((a_numBits + 31) >> 5, a_fill);
			numBits = a_numBits;
		}

		// members
		T            words;         // 00
		std::int32_t numBits{ 0 };  // 10
	};

	/**
	 * A set of bits, by index. The bits of the last word past the size have no meaning.
	 */
	template <class T>
	class hkBitFieldBase
	{
	public:
		/**
		 * One more than the highest index there is.
		 */
		[[nodiscard]] std::int32_t GetSize() const noexcept { return storage.GetSize(); }

		/**
		 * The bit at a_index; false for an index outside the field.
		 */
		[[nodiscard]] bool Get(std::int32_t a_index) const noexcept
		{
			const auto word = (a_index >> 5) - storage.GetFirstWord();
			return a_index >= 0 && a_index < GetSize() && word >= 0 && (storage.words[word] >> (a_index & 31) & 1) != 0;
		}

		/**
		 * Sets the bit at a_index, which has to be in the field. Not atomic: two threads must not write bits of one word.
		 */
		void Assign(std::int32_t a_index, bool a_value) noexcept
		{
			assert(a_index < GetSize());
			auto&      word = storage.words[(a_index >> 5) - storage.GetFirstWord()];
			const auto bit = 1u << (a_index & 31);
			word = a_value ? word | bit : word & ~bit;
		}

		void Set(std::int32_t a_index) noexcept { Assign(a_index, true); }
		void Clear(std::int32_t a_index) noexcept { Assign(a_index, false); }

		void AssignAll(bool a_value) noexcept
		{
			for (auto& word : storage.words) {
				word = a_value ? ~0u : 0u;
			}
		}

		/**
		 * How many bits are set.
		 */
		[[nodiscard]] std::int32_t CountSet() const noexcept
		{
			std::int32_t count = 0;
			ForEachSet([&count](std::int32_t) { ++count; });
			return count;
		}

		/**
		 * Calls a_visit(index) for each bit that is set, the lowest first.
		 */
		template <class F>
		void ForEachSet(F&& a_visit) const
		{
			for (std::int32_t i = 0; i < storage.words.size(); ++i) {
				for (auto word = storage.words[i]; word != 0; word &= word - 1) {
					const auto index = ((storage.GetFirstWord() + i) << 5) + std::countr_zero(word);
					if (index >= GetSize()) {
						return;
					}
					a_visit(index);
				}
			}
		}

		// members
		T storage;  // 00
	};

	/**
	 * A bit field in the container heap. A mod's own is freed with storage.words.clear_and_deallocate().
	 */
	class hkBitField :
		public hkBitFieldBase<hkBitFieldStorage<hkArray<std::uint32_t>>>  // 00
	{
	public:
		/**
		 * Makes the field a_numBits long. Words that are added get a_fill in every bit; the ones there keep theirs, so a new
		 * bit in the last old word does too.
		 */
		void Resize(std::int32_t a_numBits, bool a_fill = false) { storage.Resize(0, a_numBits, a_fill ? ~0u : 0u); }
	};
	static_assert(sizeof(hkBitField) == 0x18);

	/**
	 * An hkBitField under another name; it adds no fields.
	 */
	class hkBitFieldEx :
		public hkBitField  // 00
	{};
	static_assert(sizeof(hkBitFieldEx) == 0x18);

	/**
	 * A bit field on Havok's stack of the calling thread: it dies in the function that made it, as hkLocalArray does.
	 */
	class hkLocalBitField :
		public hkBitFieldBase<hkBitFieldStorage<hkLocalArray<std::uint32_t>>>  // 00
	{
	public:
		explicit hkLocalBitField(std::int32_t a_numBits, bool a_value = false) :
			hkBitFieldBase{ { hkLocalArray<std::uint32_t>((a_numBits + 31) >> 5), a_numBits } }
		{
			storage.words.resize((a_numBits + 31) >> 5, a_value ? ~0u : 0u);
		}
	};
	static_assert(sizeof(hkLocalBitField) == 0x28);

	/**
	 * The words of a bit field that starts at a high index: the ones below the start aren't kept. Its size is a multiple
	 * of 32.
	 */
	template <class T>
	class hkOffsetBitFieldStorage
	{
	public:
		[[nodiscard]] std::int32_t GetSize() const noexcept { return (offset + words.size()) << 5; }
		[[nodiscard]] std::int32_t GetFirstWord() const noexcept { return offset; }

		// members
		T            words;        // 00
		std::int32_t offset{ 0 };  // 10 - how many words are left out at the start
	};

	class hkOffsetBitField :
		public hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<std::uint32_t>>>  // 00
	{};
	static_assert(sizeof(hkOffsetBitField) == 0x18);

	/**
	 * An hkOffsetBitField on Havok's stack of the calling thread, for the bits from a_startBit to a_numBits.
	 */
	class hkOffsetBitFieldLocal :
		public hkBitFieldBase<hkOffsetBitFieldStorage<hkLocalArray<std::uint32_t>>>  // 00
	{
	public:
		hkOffsetBitFieldLocal(std::int32_t a_startBit, std::int32_t a_numBits, bool a_value = false) :
			hkBitFieldBase{ { hkLocalArray<std::uint32_t>(((a_numBits + 31) >> 5) - (a_startBit >> 5)), a_startBit >> 5 } }
		{
			storage.words.resize(((a_numBits + 31) >> 5) - (a_startBit >> 5), a_value ? ~0u : 0u);
		}
	};
	static_assert(sizeof(hkOffsetBitFieldLocal) == 0x28);
}
