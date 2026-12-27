#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiPoint.h"
#include "REX/W32/X3DAUDIO.h"
#include "REX/W32/XAPO.h"
#include "REX/W32/XAUDIO2.h"
#include "REX/W32/XAUDIO2FX.h"

namespace RE
{
	class BSGameSound;
	class BSIReverbType;

	namespace BSResource
	{
		struct ID;
	}

	namespace BSAudioMonitor
	{
		// Where a sound is measured as it plays: the monitor BSAudio::CreateMonitor made, and how much of the sound it gets.
		class Request
		{
		public:
			Request(std::uint16_t a_monitorID, float a_sendLevel) noexcept :
				sendLevel(a_sendLevel), monitorID(a_monitorID)
			{}

			// members
			float         sendLevel;  // 0
			std::uint16_t monitorID;  // 4
		};
		static_assert(sizeof(Request) == 0x8);

		// What BSAudio::GetReceiver gives: a pointer to the monitor's amplitude, which the audio thread writes.
		class Receiver
		{
		public:
			explicit Receiver(const float* a_amplitude) noexcept :
				amplitude(a_amplitude)
			{}

			[[nodiscard]] float GetAmplitude() const noexcept { return *amplitude; }

			// members
			const float* amplitude;  // 0
		};
		static_assert(sizeof(Receiver) == 0x8);
	}

	class __declspec(novtable) BSAudioListener
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAudioListener };
		static constexpr auto VTABLE{ VTABLE::BSAudioListener };

		virtual ~BSAudioListener() = default;  // 00

		// add
		virtual void SetPosition(const NiPoint3& a_position) = 0;                         // 01
		virtual void SetOrientation(const NiPoint3& a_front, const NiPoint3& a_top) = 0;  // 02

		// members
		NiPoint3      position;          // 08
		NiPoint3      frontOrientation;  // 14
		NiPoint3      topOrientation;    // 20
		NiPoint3      velocity;          // 2C
		std::uint64_t timeLastUpdated;   // 38
		float         unk40;             // 40
	};
	static_assert(sizeof(BSAudioListener) == 0x48);

	class __declspec(novtable) BSXAudio2AudioListener :
		public BSAudioListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSXAudio2AudioListener };
		static constexpr auto VTABLE{ VTABLE::BSXAudio2AudioListener };

		// members
		REX::W32::X3DAUDIO_LISTENER x3DListener;  // 48 - y and z are swapped, as X3DAudio has them
	};
	static_assert(sizeof(BSXAudio2AudioListener) == 0x80);

	// The audio platform behind BSAudioManager: BSXAudio2Audio, or one that plays nothing when that fails to start.
	class __declspec(novtable) BSAudio
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAudio };
		static constexpr auto VTABLE{ VTABLE::BSAudio };

		virtual ~BSAudio() = default;  // 00

		// add
		virtual bool                     Init() { return initialized = true; }                                           // 01
		virtual void                     Shutdown() { initialized = false; }                                             // 02
		virtual BSGameSound*             GetGameSound(const BSResource::ID& a_file) = 0;                                 // 03
		virtual void                     ReleaseGameSound(BSGameSound* a_sound) = 0;                                     // 04
		virtual const BSFixedString&     GetSystemName() = 0;                                                            // 05
		virtual void                     ApplyReverbType(std::uint8_t, const BSIReverbType*, std::uint64_t) { return; }  // 06 - the reverb's index, its type, how long the change takes
		virtual void                     Initialize3D() { return; }                                                      // 07
		virtual void                     Unk_08() { return; }                                                            // 08
		virtual std::uint32_t            CreateMonitor([[maybe_unused]] float a_decayTime) { return 0; }                 // 09
		virtual void                     ReleaseMonitor([[maybe_unused]] std::uint32_t a_monitorID) { return; }          // 0A
		virtual BSAudioMonitor::Receiver GetReceiver(std::uint32_t a_monitorID) = 0;                                     // 0B
		virtual void                     GetDeviceInfo() { return; }                                                     // 0C

		/**
		 * The listener's position (listener->position), a zero point while there is no listener.
		 */
		[[nodiscard]] const NiPoint3& GetListenerPosition() const
		{
			using func_t = decltype(&BSAudio::GetListenerPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1078748, 2267425) };  // VR: tested
			return func(this);
		}

		// members
		BSAudioListener* listener;        // 08
		std::uint32_t    outputChannels;  // 10
		bool             initialized;     // 14
	};
	static_assert(sizeof(BSAudio) == 0x18);

	class __declspec(novtable) BSXAudio2Audio :
		public BSAudio  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSXAudio2Audio };
		static constexpr auto VTABLE{ VTABLE::BSXAudio2Audio };

		// Null until it has started, and for good when XAudio 2 doesn't start.
		[[nodiscard]] static BSXAudio2Audio* GetSingleton()
		{
			static REL::Relocation<BSXAudio2Audio**> singleton{ REL::RelocationID(1345596, 2703146) };  // VR: tested
			return *singleton;
		}

		/**
		 * A voice that listens to the level of the sounds sent to it.
		 */
		struct XAudio2Monitor
		{
		public:
			// members
			REX::W32::IUnknown*             effectAPO;  // 00 - the effect that measures the level
			REX::W32::IXAudio27SubmixVoice* voice;      // 08
		};
		static_assert(sizeof(XAudio2Monitor) == 0x10);

		/**
		 * The monitors that listen to a sound's level, by the ID CreateMonitor gave; a released one is empty. Read them
		 * under GetMonitorLock.
		 */
		[[nodiscard]] static BSTSmallArray<XAudio2Monitor, 8>& GetActiveMonitors()
		{
			static REL::Relocation<BSTSmallArray<XAudio2Monitor, 8>*> data{ REL::VariantID(65846, 2666254, 0x387E6D0) };  // VR: checked
			return *data;
		}

		/**
		 * The released monitors, which CreateMonitor uses again.
		 */
		[[nodiscard]] static BSTSmallArray<XAudio2Monitor, 8>& GetInactiveMonitors()
		{
			static REL::Relocation<BSTSmallArray<XAudio2Monitor, 8>*> data{ REL::VariantID(850059, 2666257, 0x387E760) };  // VR: checked
			return *data;
		}

		/**
		 * The lock of GetActiveMonitors and GetInactiveMonitors.
		 */
		[[nodiscard]] static BSSpinLock& GetMonitorLock()
		{
			static REL::Relocation<BSSpinLock*> data{ REL::VariantID(1000104, 2703125, 0x5B6E038) };  // VR: checked
			return *data;
		}

		/**
		 * The speed of sound the 3D audio starts with, 24041.56 units a second. A constant.
		 */
		[[nodiscard]] static const float& GetDefaultSpeedOfSound()
		{
			static REL::Relocation<const float*> data{ REL::VariantID(207777, 207777, 0x2E4B780, 4563742) };  // VR: checked
			return *data;
		}

		// members
		REX::W32::X3DAUDIO_HANDLE x3DHandle;  // 18
	};
	static_assert(sizeof(BSXAudio2Audio) == 0x30);

	// A reverb voice and the two settings it moves between, over the ticks from transitionStart to transitionEnd.
	struct ReverbSendData
	{
	public:
		// members
		REX::W32::XAUDIO2FX_REVERB_I3DL2_PARAMETERS currentParams;    // 00
		REX::W32::XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;     // 34
		REX::W32::IUnknown*                         effectAPO;        // 68
		REX::W32::IXAudio27SubmixVoice*             reverbVoice;      // 70
		std::uint64_t                               transitionStart;  // 78
		std::uint64_t                               transitionEnd;    // 80
	};
	static_assert(sizeof(ReverbSendData) == 0x88);

	class __declspec(novtable) BSXAudio2Graph :
		public REX::W32::IXAudio2EngineCallback  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::__BSXAudio2Graph };
		static constexpr auto VTABLE{ VTABLE::__BSXAudio2Graph };

		[[nodiscard]] static BSXAudio2Graph* GetSingleton()
		{
			static REL::Relocation<BSXAudio2Graph**> singleton{ REL::RelocationID(1219921, 2703127) };  // VR: tested
			return *singleton;
		}

		// override (REX::W32::IXAudio2EngineCallback)
		void OnProcessingPassStart() noexcept override { return; }  // 00
		void OnProcessingPassEnd() noexcept override                // 01
		{
			using func_t = void (*)(BSXAudio2Graph*);
			static REL::Relocation<func_t> func{ REL::VariantID(351273, 2267567, 0x1B765D0) };  // VR: tested
			return func(this);
		}
		void OnCriticalError(REX::W32::HRESULT) noexcept override { return; }  // 02

		BSXAudio2Graph* ctor(bool a_protected)
		{
			using func_t = decltype(&BSXAudio2Graph::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(799447, 2267547) };  // VR: tested
			return func(this, a_protected);
		}

		// members
		REX::W32::IXAudio27*               instance;           // 008
		REX::W32::IXAudio27MasteringVoice* masteringVoice;     // 010
		ReverbSendData                     reverbSends[2];     // 018
		std::uint32_t                      masterChannelMask;  // 128
		std::uint32_t                      outputChannels;     // 12C
		bool                               reverbInitialized;  // 130
		bool                               valid;              // 131
		bool                               canMonitor;         // 132
	};
	static_assert(sizeof(BSXAudio2Graph) == 0x138);

	// The base of an audio effect, from the DirectX SDK's samples.
	class __declspec(novtable) CXAPOBase :
		public REX::W32::IXAPO  // 00
	{
	public:
		// add
		virtual REX::W32::HRESULT ValidateFormatDefault(REX::W32::WAVEFORMATEX* a_format, REX::W32::BOOL a_overwrite) noexcept = 0;  // 0D
		virtual ~CXAPOBase() = default;                                                                                              // 0E

		// members
		const REX::W32::XAPO_REGISTRATION_PROPERTIES* registrationProperties;  // 08
		void*                                         matrixMixFunction;       // 10
		float*                                        matrixCoefficients;      // 18
		std::uint32_t                                 srcFormatType;           // 20
		REX::W32::BOOL                                isScalarMatrix;          // 24
		REX::W32::BOOL                                isLocked;                // 28
		std::int32_t                                  referenceCount;          // 2C
	};
	static_assert(sizeof(CXAPOBase) == 0x30);

	// The effect behind BSAudio::CreateMonitor: it keeps the amplitude of what passes through it.
	class __declspec(novtable) MonitorAPO :
		public CXAPOBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__MonitorAPO };
		static constexpr auto VTABLE{ VTABLE::__MonitorAPO };

		// members
		std::uint32_t numChannels;  // 30
		float         amplitude;    // 34 - what BSAudioMonitor::Receiver points at
		float         decay;        // 38
		float         decayTime;    // 3C
	};
	static_assert(sizeof(MonitorAPO) == 0x40);

	/**
	 * A BSAudioListener of the engine's. It adds no fields to BSAudioListener.
	 */
	class __declspec(novtable) BSNullImplAudioListener :
		public BSAudioListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNullImplAudioListener };
		static constexpr auto VTABLE{ VTABLE::BSNullImplAudioListener };
	};
	static_assert(sizeof(BSNullImplAudioListener) == 0x48);

	/**
	 * A BSAudio of the engine's. It adds no fields to BSAudio.
	 */
	class __declspec(novtable) BSNullImplAudio :
		public BSAudio  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNullImplAudio };
		static constexpr auto VTABLE{ VTABLE::BSNullImplAudio };
	};
	static_assert(sizeof(BSNullImplAudio) == 0x18);

	/**
	 * The interface of a sound's data source, reference counted. Every function it adds is pure.
	 */
	class __declspec(novtable) BSAudioDataSrcBase :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAudioDataSrcBase };
		static constexpr auto VTABLE{ VTABLE::BSAudioDataSrcBase };

		// add
		virtual ~BSAudioDataSrcBase();  // 00
		virtual void Unk_01() = 0;      // 01
		virtual void Unk_02() = 0;      // 02
		virtual void GetDecayMS() = 0;  // 03 - PDB: BSXAudio2DataSrc::GetDecayMS(void)
	};
	static_assert(sizeof(BSAudioDataSrcBase) == 0x10);

	/**
	 * The data source base of the engine's source type T. Its two members are unmapped; T's own start after them.
	 */
	template <class T>
	class __declspec(novtable) BSAudioDataSrc :
		public BSAudioDataSrcBase  // 00
	{
	public:
		// members
		std::uint64_t unk10;  // 10
		std::uint64_t unk18;  // 18
	};

	/**
	 * A BSAudioDataSrc of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSXAudio2DataSrc :
		public BSAudioDataSrc<BSXAudio2DataSrc>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSXAudio2DataSrc };
		static constexpr auto VTABLE{ VTABLE::BSXAudio2DataSrc };

		/**
		 * Opens the sound's file now, when it was queued to be opened at once.
		 */
		[[nodiscard]] bool DoQueuedSyncOpen(const BSResource::ID& a_id)
		{
			using func_t = decltype(&BSXAudio2DataSrc::DoQueuedSyncOpen);
			static REL::Relocation<func_t> func{ REL::RelocationID(363610, 2267597) };  // VR: checked
			return func(this, a_id);
		}

		/**
		 * Whether the file that is opened in the background is ready; then reads its header.
		 */
		[[nodiscard]] bool DoTestAsyncOpenReady()
		{
			using func_t = decltype(&BSXAudio2DataSrc::DoTestAsyncOpenReady);
			static REL::Relocation<func_t> func{ REL::RelocationID(1079185, 2267599) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t unk20[0xC0];  // 20
	};
	static_assert(sizeof(BSXAudio2DataSrc) == 0xE0);

	/**
	 * A CXAPOBase of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSCXAPOWrapper :
		public CXAPOBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCXAPOWrapper };
		static constexpr auto VTABLE{ VTABLE::BSCXAPOWrapper };

		// add
		virtual void Unk_0F() = 0;  // 0F
		virtual void Unk_10() = 0;  // 10
		virtual void Unk_11() = 0;  // 11
		virtual void Unk_12() = 0;  // 12
	};
	static_assert(sizeof(BSCXAPOWrapper) == 0x30);
}
