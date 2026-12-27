#pragma once

namespace RE
{
	namespace BSPlatform
	{
		class BSBethesdaPlatform;

		/**
		 * The Creations marketplace's uploader. Only 1.11.240 has it.
		 */
		class __declspec(novtable) BSMarketplaceUploader
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSMarketplaceUploader };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSMarketplaceUploader };

			virtual ~BSMarketplaceUploader();  // 00

			// members
			/**
			 * The platform that made it: its constructor stores its second argument here, and 1.11.240's
			 * BSBethesdaPlatform passes itself.
			 */
			BSBethesdaPlatform* platform;  // 08
		};
		static_assert(sizeof(BSMarketplaceUploader) == 0x10);

		/**
		 * A creation (user content) as Bethesda.net lists it. Only 1.11.240 has it. Its fields are not mapped.
		 */
		class __declspec(novtable) BSUserContent
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContent };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContent };

			virtual ~BSUserContent();  // 00

			// members
			std::uint8_t unk08[0x278];  // 08
		};
		static_assert(sizeof(BSUserContent) == 0x280);

		/**
		 * A collection of creations as Bethesda.net lists it. Only 1.11.240 has it. Its fields are not mapped.
		 */
		class __declspec(novtable) BSUserContentCollection
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContentCollection };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContentCollection };

			virtual ~BSUserContentCollection();  // 00

			// members
			std::uint8_t unk08[0x1A0];  // 08
		};
		static_assert(sizeof(BSUserContentCollection) == 0x1A8);

		/**
		 * The operations on creations (download, enable, delete). Only 1.11.240 has it.
		 */
		class __declspec(novtable) BSUserContentOperations
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContentOperations };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContentOperations };

			virtual ~BSUserContentOperations();  // 00

			// members
			/**
			 * The platform that made it: its constructor stores its second argument here, and 1.11.240's
			 * BSBethesdaPlatform passes itself.
			 */
			BSBethesdaPlatform* platform;  // 08
		};
		static_assert(sizeof(BSUserContentOperations) == 0x10);

		/**
		 * The agent that searches Bethesda.net for creations. Only 1.11.240 has it.
		 */
		class __declspec(novtable) BSUserContentSearcherAgent
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUserContentSearcherAgent };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUserContentSearcherAgent };

			virtual ~BSUserContentSearcherAgent();  // 00

			// add
			virtual void Unk_01();  // 01
			virtual void Unk_02();  // 02
			virtual void Unk_03();  // 03
			virtual void Unk_04();  // 04
			virtual void Unk_05();  // 05
			virtual void Unk_06();  // 06
			virtual void Unk_07();  // 07
			virtual void Unk_08();  // 08
			virtual void Unk_09();  // 09
			virtual void Unk_0A();  // 0A
			virtual void Unk_0B();  // 0B
			virtual void Unk_0C();  // 0C
			virtual void Unk_0D();  // 0D
			virtual void Unk_0E();  // 0E

			// members
			void* unk08;  // 08, its constructor's second argument
		};
		static_assert(sizeof(BSUserContentSearcherAgent) == 0x10);
	}

	namespace BSPlatform
	{
		enum class BNetResult;
		enum class BNetStreamStatus;

		/**
		 * What is under way at Bethesda.net: its operation, its name and when it began. Its fields are not mapped. It is 0x48 bytes on
		 * 1.10.984 and 1.11.
		 */
		class __declspec(novtable) BSAsyncRequestBase
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSAsyncRequestBase };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSAsyncRequestBase };

			virtual ~BSAsyncRequestBase();  // 00

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			std::uint8_t unk08[0x20];  // 08
#else
			std::uint8_t unk08[0x38];  // 08
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(BSAsyncRequestBase) == 0x28);
#else
		static_assert(sizeof(BSAsyncRequestBase) == 0x40);
#endif

		/**
		 * A request that calls a function when it ends. T is the std::function's type; the game's own is 0x20 bytes on 1.10.163 and
		 * FO4VR, and 0x40 on 1.10.984 and 1.11, where this one starts at 48.
		 */
		template <class T>
		class BSAsyncRequest :
			public BSAsyncRequestBase  // 00
		{
		public:
			// members
			std::uint8_t callback[0x20];  // 40, 28 on FO4VR
		};
	}

	namespace BSPlatform
	{
		/**
		 * Only what is nested in it is declared.
		 */
		class BSBNETFile
		{
		public:
			class download;
			class marketplaceDownload;
			class modDownload;
		};

		/**
		 * A class of the engine's. Its fields are not mapped. Only 1.10.984 and 1.11 have it. It is 0x90 bytes on 1.11. The
		 * declared size is the smaller one.
		 */
		class __declspec(novtable) BSBNETFile::download
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSBNETFile__download };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSBNETFile__download };

			// add
			virtual ~download();        // 00
			virtual void Unk_01() = 0;  // 01
			virtual void Unk_02() = 0;  // 02
			virtual void Unk_03() = 0;  // 03
			virtual void Unk_04();      // 04
			virtual void Unk_05() = 0;  // 05

			// members
			std::uint8_t unk08[0x40];  // 08
		};
		static_assert(sizeof(BSBNETFile::download) == 0x48);

		/**
		 * A class of the engine's. Its fields are not mapped. Only 1.11 has it.
		 */
		class __declspec(novtable) BSBNETImage
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSBNETImage };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSBNETImage };

			// add
			virtual void Unk_00() = 0;  // 00
			virtual void Unk_01() = 0;  // 01
			virtual void Unk_02() = 0;  // 02
			virtual void Unk_03() = 0;  // 03
			virtual void Unk_04() = 0;  // 04
			virtual void Unk_05();      // 05
			virtual void Unk_06();      // 06

			// members
			std::uint8_t unk08[0x28];  // 08
		};
		static_assert(sizeof(BSBNETImage) == 0x30);

		/**
		 * A BSAsyncRequest of the engine's. Its fields are not mapped. It is 0xC8 bytes on 1.10.984 and 1.11. The declared
		 * size is the smaller one.
		 */
		class __declspec(novtable) BSDownloadRequest :
			public BSPlatform::BSAsyncRequest<std::function<void __cdecl(BSPlatform::BNetResult, unsigned __int64, char const* __ptr64)>>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSDownloadRequest };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSDownloadRequest };

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			std::uint8_t unk48[0x30];  // 48
#else
			std::uint8_t unk60[0x30];  // 60
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(BSDownloadRequest) == 0x78);
#else
		static_assert(sizeof(BSDownloadRequest) == 0x90);
#endif

		/**
		 * A BSAsyncRequest of the engine's. Its fields are not mapped. It is 0xC0 bytes on 1.10.984 and 1.11. The declared
		 * size is the smaller one.
		 */
		class __declspec(novtable) BSUploadRequest :
			public BSPlatform::BSAsyncRequest<std::function<void __cdecl(BSPlatform::BNetResult, unsigned __int64)>>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUploadRequest };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUploadRequest };

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			std::uint8_t unk48[0x38];  // 48
#else
			std::uint8_t unk60[0x38];  // 60
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(BSUploadRequest) == 0x80);
#else
		static_assert(sizeof(BSUploadRequest) == 0x98);
#endif

		/**
		 * A BSAsyncRequest of the engine's. Its fields are not mapped. Only 1.11 has it.
		 */
		class __declspec(novtable) BSUploadWithProgressRequest :
			public BSPlatform::BSAsyncRequest<std::function<void __cdecl(BSPlatform::BNetResult, unsigned __int64)>>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSUploadWithProgressRequest };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSUploadWithProgressRequest };

			// members
			std::uint8_t unk60[0x40];  // 60
		};
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(BSUploadWithProgressRequest) == 0xA0);
#endif

		/**
		 * A download of the engine's. Its fields are not mapped. Only 1.11 has it.
		 */
		class __declspec(novtable) BSBNETFile::marketplaceDownload :
			public BSPlatform::BSBNETFile::download  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSBNETFile__marketplaceDownload };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSBNETFile__marketplaceDownload };

			class marketplaceModDownload;
			class marketplaceModStream;

			// members
			std::uint8_t unk48[0x78];  // 48
		};
		static_assert(sizeof(BSBNETFile::marketplaceDownload) == 0xC0);

		/**
		 * A download of the engine's. Its fields are not mapped. Only 1.10.984 has it.
		 */
		class __declspec(novtable) BSBNETFile::modDownload :
			public BSPlatform::BSBNETFile::download  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSBNETFile__modDownload };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSBNETFile__modDownload };

			// members
			std::uint8_t unk48[0x20];  // 48
		};
		static_assert(sizeof(BSBNETFile::modDownload) == 0x68);

		/**
		 * A BSBNETImage of the engine's. Its fields are not mapped. Only 1.11 has it.
		 */
		class __declspec(novtable) BSMarketplaceImage :
			public BSPlatform::BSBNETImage  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSMarketplaceImage };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSMarketplaceImage };

			// members
			std::uint8_t unk30[0x20];  // 30
		};
		static_assert(sizeof(BSMarketplaceImage) == 0x50);

		/**
		 * Only what is nested in it is declared.
		 */
		class BSBNETFile::marketplaceDownload::marketplaceModDownload
		{
		public:
			class marketplaceDownloadRequest;
		};

		/**
		 * A BSAsyncRequest of the engine's. Its fields are not mapped. Only 1.11 has it.
		 */
		class __declspec(novtable) BSBNETFile::marketplaceDownload::marketplaceModDownload::marketplaceDownloadRequest :
			public BSPlatform::BSAsyncRequest<std::function<void __cdecl(BSPlatform::BNetResult, unsigned __int64, char const* __ptr64)>>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSBNETFile__marketplaceDownload__marketplaceModDownload__marketplaceDownloadRequest };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSBNETFile__marketplaceDownload__marketplaceModDownload__marketplaceDownloadRequest };

			// members
			std::uint8_t unk60[0x30];  // 60
		};
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(BSBNETFile::marketplaceDownload::marketplaceModDownload::marketplaceDownloadRequest) == 0x90);
#endif

		/**
		 * Only what is nested in it is declared.
		 */
		class BSBNETFile::marketplaceDownload::marketplaceModStream
		{
		public:
			class marketplaceStreamRequest;
		};

		/**
		 * A BSAsyncRequest of the engine's. Its fields are not mapped. Only 1.11 has it.
		 */
		class __declspec(novtable) BSBNETFile::marketplaceDownload::marketplaceModStream::marketplaceStreamRequest :
			public BSPlatform::BSAsyncRequest<std::function<void __cdecl(BSPlatform::BNetResult, unsigned __int64, BSPlatform::BNetStreamStatus, std::uint8_t* __ptr64, unsigned __int64)>>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPlatform__BSBNETFile__marketplaceDownload__marketplaceModStream__marketplaceStreamRequest };
			static constexpr auto VTABLE{ VTABLE::BSPlatform__BSBNETFile__marketplaceDownload__marketplaceModStream__marketplaceStreamRequest };

			// members
			std::uint8_t unk60[0x38];  // 60
		};
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(BSBNETFile::marketplaceDownload::marketplaceModStream::marketplaceStreamRequest) == 0x98);
#endif
	}
}
