#pragma once

namespace RE
{
	namespace BSTextureStreamer
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) TextureModifyBatch
		{
		public:
			static constexpr auto RTTI{ RTTI::BSTextureStreamer__TextureModifyBatch };
			static constexpr auto VTABLE{ VTABLE::BSTextureStreamer__TextureModifyBatch };

			// add
			virtual ~TextureModifyBatch();  // 00
			virtual void Unk_01();          // 01
			virtual void Cleanup();         // 02 - PDB: BSTextureStreamer::TextureModifyBatchNoLimit::Cleanup(void)

			// members
			std::uint8_t unk08[0x10];  // 08
		};
		static_assert(sizeof(TextureModifyBatch) == 0x18);
	}

	namespace BSTextureStreamer
	{
		/**
		 * A BSTextureStreamer::TextureModifyBatch of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) TextureModifyBatchNoLimit :
			public BSTextureStreamer::TextureModifyBatch  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSTextureStreamer__TextureModifyBatchNoLimit };
			static constexpr auto VTABLE{ VTABLE::BSTextureStreamer__TextureModifyBatchNoLimit };

			// members
			std::uint8_t unk18[0x50];  // 18
		};
		static_assert(sizeof(TextureModifyBatchNoLimit) == 0x68);
	}
}
