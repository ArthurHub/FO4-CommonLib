#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	class TESTopicInfo;

	enum class SUBTITLE_PRIORITY : std::int32_t
	{
		kLow = 0x0,
		kNormal = 0x1,
		kHigh = 0x2,
		kForce = 0x3,
		kTotal = 0x4
	};

	// A line someone speaks near the player, waiting in SubtitleManager's queue for its turn on the screen.
	class SubtitleInfo
	{
	public:
		// members
		ObjectRefHandle                               speaker;         // 00
		BSFixedStringCS                               subtitleText;    // 08
		TESTopicInfo*                                 topicInfo;       // 10
		REX::EnumSet<SUBTITLE_PRIORITY, std::int32_t> priority;        // 18
		float                                         distFromPlayer;  // 1C
	};
	static_assert(sizeof(SubtitleInfo) == 0x20);

	// The subtitles waiting to be shown, and the one on the screen. Read the queue under GetRWLock().
	class SubtitleManager :
		public BSTSingletonSDM<SubtitleManager>  // 00
	{
	public:
		[[nodiscard]] static SubtitleManager* GetSingleton()
		{
			static REL::Relocation<SubtitleManager**> singleton{ REL::RelocationID(740511, 2689088, 740511, 4796374) };  // VR: tested
			return *singleton;
		}

		[[nodiscard]] static BSReadWriteLock& GetRWLock()
		{
			static REL::Relocation<BSReadWriteLock*> rwLock{ REL::RelocationID(589656, 2701704) };  // VR: tested
			return *rwLock;
		}

		/**
		 * Queues a subtitle for a speaker, as a spoken line does: kHigh when a_highPriority, else kNormal, unless a_info's
		 * priority is kLow or kForce. A line above kLow drops the queued kLow ones. While the dialogue menu is open only its
		 * speaker's and its scene's lines are taken; otherwise a subtitle setting decides. Takes GetRWLock().
		 */
		void ShowSubtitle(TESObjectREFR* a_speaker, const BSFixedStringCS& a_text, TESTopicInfo* a_info, bool a_highPriority)
		{
			using func_t = decltype(&SubtitleManager::ShowSubtitle);
			static REL::Relocation<func_t> func{ REL::RelocationID(875508, 2249542) };  // VR: tested
			return func(this, a_speaker, a_text, a_info, a_highPriority);
		}

		/**
		 * Drops a speaker's subtitles from the queue and, when it is on the screen, takes it off. Takes GetRWLock().
		 */
		void HideSubtitle(TESObjectREFR* a_speaker)
		{
			using func_t = decltype(&SubtitleManager::HideSubtitle);
			static REL::Relocation<func_t> func{ REL::RelocationID(755147, 2249543) };  // VR: tested
			return func(this, a_speaker);
		}

		/**
		 * Empties the queue and takes the subtitle off the screen.
		 */
		void KillSubtitles()
		{
			using func_t = decltype(&SubtitleManager::KillSubtitles);
			static REL::Relocation<func_t> func{ REL::RelocationID(1006982, 2249544) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<SubtitleInfo>                       subtitlePriorityArray;  // 08
		ObjectRefHandle                              currentSpeaker;         // 20
		BSTValueEventSource<HUDSubtitleDisplayEvent> subtitleDisplayData;    // 28
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(SubtitleManager) == 0x58);
#else
	static_assert(sizeof(SubtitleManager) == 0x50);
#endif
}
