#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MoviePlayer
	{
	public:
		static constexpr auto RTTI{ RTTI::MoviePlayer };
		static constexpr auto VTABLE{ VTABLE::MoviePlayer };

		// add
		virtual ~MoviePlayer();  // 00
		virtual void Unk_01();   // 01
		virtual void Unk_02();   // 02
		virtual void Unk_03();   // 03
		virtual void Unk_04();   // 04
		virtual void Unk_05();   // 05
		virtual void Unk_06();   // 06
		virtual void Unk_07();   // 07
		virtual void Unk_08();   // 08
		virtual void Unk_09();   // 09
		virtual void Unk_0A();   // 0A
		virtual void Unk_0B();   // 0B
		virtual void Unk_0C();   // 0C
		virtual void Unk_0D();   // 0D

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk08[0x58];  // VR 08
#else
		std::uint8_t unk08[0x50];  // 08
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MoviePlayer) == 0x60);
#else
	static_assert(sizeof(MoviePlayer) == 0x58);
#endif

	/**
	 * A MoviePlayer of the engine's. It adds no fields to MoviePlayer.
	 */
	class __declspec(novtable) BGSMoviePlayer :
		public MoviePlayer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMoviePlayer };
		static constexpr auto VTABLE{ VTABLE::BGSMoviePlayer };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSMoviePlayer) == 0x60);
#else
	static_assert(sizeof(BGSMoviePlayer) == 0x58);
#endif
}
