#pragma once

namespace RE
{
	namespace bnet
	{
		/**
		 * The interface of the old Bethesda.net client's downloaders. Both its functions are pure; its code writes
		 * only the vtable pointer. Only 1.10.163 and VR have it. It adds no fields.
		 */
		class __declspec(novtable) IDownloader
		{
		public:
			static constexpr auto RTTI{ RTTI::bnet__IDownloader };
			static constexpr auto VTABLE{ VTABLE::bnet__IDownloader };

			// add
			virtual void Unk_00() = 0;  // 00
			virtual void Unk_01() = 0;  // 01
		};
		static_assert(sizeof(IDownloader) == 0x8);

		/**
		 * The interface of the old Bethesda.net client's user content uploaders. Both its functions are pure; its
		 * code writes only the vtable pointer. Only 1.10.163 and VR have it. It adds no fields.
		 */
		class __declspec(novtable) IUgcUploader
		{
		public:
			static constexpr auto RTTI{ RTTI::bnet__IUgcUploader };
			static constexpr auto VTABLE{ VTABLE::bnet__IUgcUploader };

			// add
			virtual void Unk_00() = 0;  // 00
			virtual void Unk_01() = 0;  // 01
		};
		static_assert(sizeof(IUgcUploader) == 0x8);

		namespace Mods
		{
			/**
			 * The base of a creation's preference update for Bethesda.net. Only 1.11.240 has it. Its fields are not
			 * mapped.
			 */
			class __declspec(novtable) BaseUpdatePreferenceInfo
			{
			public:
				static constexpr auto RTTI{ RTTI::bnet__Mods__BaseUpdatePreferenceInfo };
				static constexpr auto VTABLE{ VTABLE::bnet__Mods__BaseUpdatePreferenceInfo };

				virtual ~BaseUpdatePreferenceInfo();  // 00

				// members
				std::uint8_t unk08[0x18];  // 08
			};
			static_assert(sizeof(BaseUpdatePreferenceInfo) == 0x20);

			/**
			 * A creation's content preference update. Only 1.11.240 has it. Its fields are not mapped.
			 */
			class __declspec(novtable) UpdateContentPreferenceInfo :
				public BaseUpdatePreferenceInfo  // 00
			{
			public:
				static constexpr auto RTTI{ RTTI::bnet__Mods__UpdateContentPreferenceInfo };
				static constexpr auto VTABLE{ VTABLE::bnet__Mods__UpdateContentPreferenceInfo };

				~UpdateContentPreferenceInfo() override;  // 00

				// members
				std::uint8_t unk20[0x8];  // 20
			};
			static_assert(sizeof(UpdateContentPreferenceInfo) == 0x28);
		}
	}
}
