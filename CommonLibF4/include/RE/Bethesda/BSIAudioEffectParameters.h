#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIAudioEffectParameters
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIAudioEffectParameters };
		static constexpr auto VTABLE{ VTABLE::BSIAudioEffectParameters };

		// add
		virtual ~BSIAudioEffectParameters();                                      // 00
		virtual void GetKey();                                                    // 01 - PDB: BSAudioEffects::BSOverdriveParams::GetKey(void)
		virtual void Unk_02();                                                    // 02
		virtual void Clone();                                                     // 03 - PDB: BSAudioEffects::BSOverdriveParams::Clone(void)
		virtual bool IsEqual(BSIAudioEffectParameters& a_audioEffectParameters);  // 04
		virtual void QSerializationSize();                                        // 05 - PDB: BSAudioEffects::BSOverdriveParams::QSerializationSize(void)
		virtual bool Serialize(BSStorage& a_storage);                             // 06
		virtual bool Deserialize(BSStorage& a_storage);                           // 07
	};
	static_assert(sizeof(BSIAudioEffectParameters) == 0x8);

	namespace BSAudioEffects
	{
		/**
		 * A BSIAudioEffectParameters of the engine's.
		 */
		class __declspec(novtable) BSDelayEffectParams :
			public BSIAudioEffectParameters  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSAudioEffects__BSDelayEffectParams };
			static constexpr auto VTABLE{ VTABLE::BSAudioEffects__BSDelayEffectParams };

			// members
			float         wetPercent;       // 08
			float         feedbackPercent;  // 0C
			std::uint32_t delayMS;          // 10
		};
		static_assert(sizeof(BSDelayEffectParams) == 0x18);
	}

	namespace BSAudioEffects
	{
		/**
		 * A BSIAudioEffectParameters of the engine's.
		 */
		class __declspec(novtable) BSOverdriveParams :
			public BSIAudioEffectParameters  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSAudioEffects__BSOverdriveParams };
			static constexpr auto VTABLE{ VTABLE::BSAudioEffects__BSOverdriveParams };

			// members
			float inputGain;      // 08
			float outputGain;     // 0C
			float lowThreshold;   // 10
			float highThreshold;  // 14
		};
		static_assert(sizeof(BSOverdriveParams) == 0x18);
	}

	namespace BSAudioEffects
	{
		/**
		 * A BSIAudioEffectParameters of the engine's.
		 */
		class __declspec(novtable) BSStateVariableFilterParams :
			public BSIAudioEffectParameters  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSAudioEffects__BSStateVariableFilterParams };
			static constexpr auto VTABLE{ VTABLE::BSAudioEffects__BSStateVariableFilterParams };

			// members
			float         centerFrequency;  // 08
			float         qValue;           // 0C
			std::uint32_t filterMode;       // 10
		};
		static_assert(sizeof(BSStateVariableFilterParams) == 0x18);
	}
}
