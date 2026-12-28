#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkPackfileWriter.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkClass;
	class hkClassNameRegistry;
	class hkObjectResource;
	class hkResource;
	class hkStreamReader;
	class hkStreamWriter;
	class hkTypeInfoRegistry;

	/**
	 * Reads and writes Havok objects as files, packfiles (.hkx) and tagfiles both. It is the way the game reads them.
	 */
	struct hkSerializeUtil
	{
	public:
		struct FormatDetails;

		/**
		 * What went wrong, the first thing only. Set id to kNone before a call.
		 */
		struct ErrorDetails
		{
		public:
			enum class ErrorID : std::int32_t
			{
				kNone = 0,
				kReadFailed = 1,
				kUnsupportedFormat = 2,
				kPackfilePlatform = 3,  // a packfile of another platform's layout
				kVersioningFailed = 4,  // of an older version of Havok, that couldn't be brought up to this one
				kNonHeapObject = 5,
				kLoadFailed = 6,
				kDeprecatedNotInitialized = 7  // an old format the game has no reader for
			};

			// members
			hkEnum<ErrorID, std::int32_t> id{ ErrorID::kNone };  // 00
			hkStringPtr                   message;               // 08
		};
		static_assert(sizeof(ErrorDetails) == 0x10);

		struct LoadOptions
		{
		public:
			enum class Flag : std::int32_t
			{
				kNone = 0,
				kFailIfVersioning = 1u << 0,  // refuse a file of an older version
				kForced = 1u << 1
			};

			// members
			hkFlags<Flag, std::int32_t> flags{ Flag::kNone };          // 00
			const hkClassNameRegistry*  classNameRegistry{ nullptr };  // 08 - null: the game's hkBuiltinTypeRegistry's
			const hkTypeInfoRegistry*   typeInfoRegistry{ nullptr };   // 10
		};
		static_assert(sizeof(LoadOptions) == 0x18);

		enum class SaveFlag : std::int32_t
		{
			kNone = 0,        // a binary tagfile
			kText = 1u << 0,  // an XML tagfile
			kSerializeIgnoredMembers = 1u << 1,
			kWriteAttributes = 1u << 2,
			kConcise = 1u << 3  // leaves out what only helps a reader, as the comments of an XML file
		};

		/**
		 * The file's objects, in one block of memory where the format allows it, owned by the resource: dropping its last
		 * reference frees them. They aren't counted themselves. Null when it fails.
		 */
		[[nodiscard]] static hkResource* Load(hkStreamReader* a_reader, ErrorDetails* a_error = nullptr, LoadOptions a_options = {})
		{
			using func_t = hkResource* (*)(hkStreamReader*, ErrorDetails*, LoadOptions*);
			static REL::Relocation<func_t> func{ REL::RelocationID(700636, 2256095) };  // VR: tested
			return func(a_reader, a_error, &a_options);
		}

		/**
		 * The file's objects, each made on the Havok heap and counted, so that one can outlive the resource:
		 * hkObjectResource::StealContentsPointer hands out the top one. Null when it fails.
		 */
		[[nodiscard]] static hkObjectResource* LoadOnHeap(hkStreamReader* a_reader, ErrorDetails* a_error = nullptr, LoadOptions a_options = {})
		{
			using func_t = hkObjectResource* (*)(hkStreamReader*, ErrorDetails*, LoadOptions*);
			static REL::Relocation<func_t> func{ REL::RelocationID(19472, 2256098) };  // VR: tested
			return func(a_reader, a_error, &a_options);
		}

		/**
		 * LoadOnHeap from the a_size bytes of a file in memory.
		 */
		[[nodiscard]] static hkObjectResource* LoadOnHeap(const void* a_data, std::int32_t a_size, ErrorDetails* a_error = nullptr, LoadOptions a_options = {})
		{
			using func_t = hkObjectResource* (*)(const void*, std::int32_t, ErrorDetails*, LoadOptions*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1467788, 2256100) };  // VR: tested
			return func(a_data, a_size, a_error, &a_options);
		}

		/**
		 * Writes a_object, of the class a_class, and all it points to, as a tagfile.
		 */
		static hkResult Save(const void* a_object, const hkClass& a_class, hkStreamWriter* a_writer, SaveFlag a_flags = SaveFlag::kNone)
		{
			using func_t = hkResult (*)(const void*, const hkClass&, hkStreamWriter*, SaveFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(521404, 2256103) };  // VR: tested
			return func(a_object, a_class, a_writer, a_flags);
		}

		/**
		 * Writes a_object, of the class a_class, and all it points to as a binary packfile (.hkx) for the platform a_options names. kText
		 * isn't supported here: it writes nothing.
		 */
		static hkResult SavePackfile(const void* a_object, const hkClass& a_class, hkStreamWriter* a_writer, const hkPackfileWriter::Options& a_options, hkPackfileWriter::AddObjectListener* a_listener = nullptr, SaveFlag a_flags = SaveFlag::kNone)
		{
			using func_t = decltype(&hkSerializeUtil::SavePackfile);
			static REL::Relocation<func_t> func{ REL::RelocationID(935612, 2256101) };  // VR: checked
			return func(a_object, a_class, a_writer, a_options, a_listener, a_flags);
		}
	};

	/**
	 * The reader of the formats from before Havok 7. The game's build may have one that does nothing: IsEnabled says.
	 */
	class __declspec(novtable) hkSerializeDeprecated :
		public hkReferencedObject,                 // 00
		public hkSingleton<hkSerializeDeprecated>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSerializeDeprecated };
		static constexpr auto VTABLE{ VTABLE::hkSerializeDeprecated };

		struct XmlPackfileHeader;

		/**
		 * The game's, or null before Havok is started.
		 */
		[[nodiscard]] static hkSerializeDeprecated* GetSingleton()
		{
			static REL::Relocation<hkSerializeDeprecated**> singleton{ REL::RelocationID(403624, 403624) };  // VR: tested
			return *singleton;
		}

		// add
		virtual bool              IsEnabled() const;                                                                                                                                                                                                                // 04
		virtual hkResult          SaveXmlPackfile(const void* a_object, const hkClass& a_class, hkStreamWriter* a_writer, const hkPackfileWriter::Options& a_options, hkPackfileWriter::AddObjectListener* a_listener, hkSerializeUtil::ErrorDetails* a_errorOut);  // 05
		virtual hkBool32          IsLoadable(const hkSerializeUtil::FormatDetails& a_details);                                                                                                                                                                      // 06
		virtual hkResource*       LoadOldPackfile(hkStreamReader& a_reader, const hkSerializeUtil::FormatDetails& a_details, hkSerializeUtil::ErrorDetails* a_errorOut);                                                                                            // 07
		virtual hkObjectResource* LoadOldPackfileOnHeap(hkStreamReader& a_reader, const hkSerializeUtil::FormatDetails& a_details, hkSerializeUtil::ErrorDetails* a_errorOut);                                                                                      // 08
		virtual hkResult          ReadXmlPackfileHeader(hkStreamReader* a_reader, XmlPackfileHeader& a_headerOut, hkSerializeUtil::ErrorDetails* a_errorOut);                                                                                                       // 09
	};
	static_assert(sizeof(hkSerializeDeprecated) == 0x10);
}
