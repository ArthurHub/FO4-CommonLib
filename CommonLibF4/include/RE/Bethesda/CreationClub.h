#pragma once

namespace RE
{
	namespace CreationClub
	{
		/**
		 * A class of the engine's. Its fields are not mapped. 1.10.163 and 1.10.984 have it, 1.11 and VR do not.
		 */
		class __declspec(novtable) AsyncModRequest
		{
		public:
			static constexpr auto RTTI{ RTTI::CreationClub__AsyncModRequest };
			static constexpr auto VTABLE{ VTABLE::CreationClub__AsyncModRequest };

			// add
			virtual ~AsyncModRequest();  // 00

			// members
			std::uint8_t unk08[0x18];  // 08
		};
		static_assert(sizeof(AsyncModRequest) == 0x20);

		/**
		 * An AsyncModRequest of the engine's. Its fields are not mapped. 1.10.163 and 1.10.984 have it, 1.11 and VR do not.
		 */
		class __declspec(novtable) CreationListRequest :
			public CreationClub::AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::CreationClub__CreationListRequest };
			static constexpr auto VTABLE{ VTABLE::CreationClub__CreationListRequest };

			// members
			std::uint8_t unk20[0x18];  // 20
		};
		static_assert(sizeof(CreationListRequest) == 0x38);

		/**
		 * An AsyncModRequest of the engine's. Its fields are not mapped. 1.10.163 and 1.10.984 have it, 1.11 and VR do not.
		 */
		class __declspec(novtable) DownloadCreationRequest :
			public CreationClub::AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::CreationClub__DownloadCreationRequest };
			static constexpr auto VTABLE{ VTABLE::CreationClub__DownloadCreationRequest };

			// members
			std::uint8_t unk20[0x10];  // 20
		};
		static_assert(sizeof(DownloadCreationRequest) == 0x30);

		/**
		 * An AsyncModRequest of the engine's. Its fields are not mapped. 1.10.163 and 1.10.984 have it, 1.11 and VR do not. It
		 * is 0x150 bytes on 1.10.984. The declared size is the smaller one.
		 */
		class __declspec(novtable) GetCreationRequest :
			public CreationClub::AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::CreationClub__GetCreationRequest };
			static constexpr auto VTABLE{ VTABLE::CreationClub__GetCreationRequest };

			// members
			std::uint8_t unk20[0x120];  // 20
		};
		static_assert(sizeof(GetCreationRequest) == 0x140);
	}
}
