#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"
#include "RE/NetImmerse/NiTLargeArray.h"
#include "RE/NetImmerse/NiTPointerMap.h"

namespace RE
{
	class NiBinaryStream;
	class NiObject;
	class NiObjectGroup;
	class NiSearchPath;

	struct BSStreamHeader
	{
	public:
		// members
		std::uint32_t version;            // 000
		char          author[64];         // 004
		char          processScript[64];  // 044
		char          exportScript[64];   // 084
		char          maxFilePath[260];   // 0C4
	};
	static_assert(sizeof(BSStreamHeader) == 0x1C8);

	class __declspec(novtable) NiStream
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStream };
		static constexpr auto VTABLE{ VTABLE::NiStream };

		virtual ~NiStream();  // 00

		// add
		// MSVC lays overloads out in the reverse of their order here, which is the game's
		virtual bool          Load(const char* a_fileName);                         // 03
		virtual bool          Load(char* a_buffer, std::uint64_t a_bufferSize);     // 02
		virtual bool          Load(NiBinaryStream* a_istr);                         // 01
		virtual bool          Save(const char* a_fileName);                         // 06
		virtual bool          Save(char*& a_buffer, std::uint64_t& a_bufferSize);   // 05
		virtual bool          Save(NiBinaryStream* a_ostr);                         // 04
		virtual bool          RegisterFixedString(const BSFixedString& a_string);   // 07
		virtual bool          RegisterSaveObject(NiObject* a_object);               // 08
		virtual void          ChangeObject(NiObject* a_newObject);                  // 09
		virtual std::uint32_t GetLinkIDFromObject(const NiObject* a_object) const;  // 0A
		virtual void          SaveLinkID(const NiObject* a_object);                 // 0B
		virtual bool          LoadHeader();                                         // 0C
		virtual void          SaveHeader();                                         // 0D
		virtual bool          LoadStream();                                         // 0E
		virtual bool          SaveStream();                                         // 0F
		virtual void          RegisterObjects();                                    // 10
		virtual void          LoadTopLevelObjects();                                // 11
		virtual void          SaveTopLevelObjects();                                // 12
		virtual bool          LoadObject();                                         // 13
		virtual std::uint64_t PreSaveObjectSizeTable();                             // 14
		virtual bool          SaveObjectSizeTable(std::uint64_t a_startOffset);     // 15
		virtual bool          LoadObjectSizeTable();                                // 16

		[[nodiscard]] std::string_view GetFileName() const { return fileName; }

		/**
		 * Makes an empty stream as the game does. Destroy frees it again.
		 */
		[[nodiscard]] static NiStream* Create()
		{
			auto* stream = static_cast<NiStream*>(aligned_alloc(0x8, sizeof(NiStream)));
			return stream ? stream->ctor() : nullptr;
		}

		/**
		 * Runs the game's destructor and frees a stream that Create made.
		 */
		void Destroy()
		{
			dtor();
			free(this);
		}

		/**
		 * Adds a_object to topObjects, the objects Save writes.
		 */
		void InsertObject(NiObject* a_object)
		{
			using func_t = decltype(&NiStream::InsertObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(233983, 2270570) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * Adds a loader for the class a_className, the function streams call to make an object of it. The class name
		 * is the one the file stores; the string isn't copied.
		 */
		static void RegisterLoader(const char* a_className, NiObject* (*a_create)())
		{
			using func_t = decltype(&NiStream::RegisterLoader);
			static REL::Relocation<func_t> func{ REL::RelocationID(1436888, 2270597) };  // VR: tested
			return func(a_className, a_create);
		}

		/**
		 * Removes the loader RegisterLoader added for a_className.
		 */
		static void UnregisterLoader(const char* a_className)
		{
			using func_t = decltype(&NiStream::UnregisterLoader);
			static REL::Relocation<func_t> func{ REL::RelocationID(1171041, 2270598) };  // VR: tested
			return func(a_className);
		}

		/**
		 * Makes a new object of the class a_className names through the loader RegisterLoader added for it; null for a
		 * class without one.
		 */
		[[nodiscard]] static NiObject* CreateObjectByRTTI(const char* a_className)
		{
			using func_t = decltype(&NiStream::CreateObjectByRTTI);
			static REL::Relocation<func_t> func{ REL::VariantID(705252, 2270603, 0x1C3AD30) };  // VR: tested
			return func(a_className);
		}

		/**
		 * Adds a_function to NiStream's global list of post-process functions; UnregisterPostProcessFunction takes it
		 * out again.
		 */
		static void RegisterPostProcessFunction(void (*a_function)(NiStream&, NiObject*))
		{
			using func_t = decltype(&NiStream::RegisterPostProcessFunction);
			static REL::Relocation<func_t> func{ REL::RelocationID(466016, 2270599) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Takes a_function out of NiStream's global list of post-process functions; nothing when it isn't there.
		 */
		static void UnregisterPostProcessFunction(void (*a_function)(NiStream&, NiObject*))
		{
			using func_t = decltype(&NiStream::UnregisterPostProcessFunction);
			static REL::Relocation<func_t> func{ REL::RelocationID(200468, 2270600) };  // VR: tested
			return func(a_function);
		}

		/**
		 * The NIF version a_version names: up to four dot-separated numbers, one byte each from the top
		 * ("20.2.0.7" is 0x14020007).
		 */
		[[nodiscard]] static std::uint32_t GetVersionFromString(const char* a_version)
		{
			using func_t = decltype(&NiStream::GetVersionFromString);
			static REL::Relocation<func_t> func{ REL::VariantID(165215, 2270579, 0x1C39FD0, 4491754) };  // VR: tested
			return func(a_version);
		}

		/**
		 * Empties topObjects and fixedStrings and zeroes objectSizes, under the streams' global lock.
		 */
		void RemoveAllObjects()
		{
			using func_t = decltype(&NiStream::RemoveAllObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(299449, 2270572) };  // VR: tested
			return func(this);
		}

		/**
		 * The object group a_id names: groups[a_id], as the loaders read it (no bounds check).
		 */
		[[nodiscard]] NiObjectGroup* GetGroupFromID(std::uint32_t a_id) const
		{
			using func_t = decltype(&NiStream::GetGroupFromID);
			static REL::Relocation<func_t> func{ REL::RelocationID(479977, 2270596) };  // VR: tested
			return func(this, a_id);
		}

		/**
		 * Copies filePath into a_path (MAX_PATH characters, whatever a_size says) the first time it is asked after the
		 * search path was reset (a global flag), and answers true; false after.
		 */
		bool GetNextSearchPath(char* a_path, std::uint32_t a_size)
		{
			using func_t = decltype(&NiStream::GetNextSearchPath);
			static REL::Relocation<func_t> func{ REL::VariantID(957024, 2270605, 0x1C3AE20) };  // VR: tested
			return func(this, a_path, a_size);
		}

		/**
		 * Takes a_object out of topObjects (InsertObject's list), dropping its reference; nothing when it isn't there.
		 */
		void RemoveObject(NiObject* a_object)
		{
			using func_t = decltype(&NiStream::RemoveObject);
			static REL::Relocation<func_t> func{ REL::VariantID(1190872, 2270571, 0x1C39B00) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * Copies a_path into filePath, which it then makes a standard path (NiPath); null or empty clears it.
		 */
		void SetFilePath(const char* a_path)
		{
			using func_t = decltype(&NiStream::SetFilePath);
			static REL::Relocation<func_t> func{ REL::VariantID(1489350, 2270604, 0x1C3ADC0) };  // VR: tested
			return func(this, a_path);
		}

		/**
		 * In LoadBinary: adds a_count, the number of link IDs the object reads, to the loading thread's list of link-ID
		 * counts. It doesn't read the stream.
		 */
		void SetNumberOfLinkIDs(std::uint32_t a_count)
		{
			using func_t = decltype(&NiStream::SetNumberOfLinkIDs);
			static REL::Relocation<func_t> func{ REL::VariantID(134524, 2270595, 0x1C3A980) };  // VR: checked
			return func(this, a_count);
		}

		/**
		 * NiStream's static data's start-up (the engine's _SDMInit): its loader and post-process tables. The engine runs it
		 * once at start-up; a second run drops the loaders registered since. The name is FO4-CommonLib's: _SDMInit is
		 * reserved in C++.
		 */
		static void SDMInit()
		{
			using func_t = decltype(&NiStream::SDMInit);
			static REL::Relocation<func_t> func{ REL::VariantID(107101, 2270601, 0x1C3ABC0) };  // VR: tested
			return func();
		}

		/**
		 * NiStream's static data's shut-down (the engine's _SDMShutdown): frees what SDMInit made. The name is
		 * FO4-CommonLib's: _SDMShutdown is reserved in C++.
		 */
		static void SDMShutdown()
		{
			using func_t = decltype(&NiStream::SDMShutdown);
			static REL::Relocation<func_t> func{ REL::RelocationID(532175, 2270602) };  // VR: tested
			return func();
		}

		/**
		 * In LoadBinary: reads one link ID from istr and keeps it for LinkObject.
		 */
		void ReadLinkID()
		{
			using func_t = decltype(&NiStream::ReadLinkID);
			static REL::Relocation<func_t> func{ REL::RelocationID(866624, 2270590) };  // VR: checked
			return func(this);
		}

		/**
		 * In LoadBinary: reads a count from istr, keeps it, then reads that many link IDs (ReadLinkID).
		 */
		void ReadMultipleLinkIDs()
		{
			using func_t = decltype(&NiStream::ReadMultipleLinkIDs);
			static REL::Relocation<func_t> func{ REL::RelocationID(68884, 2270591) };  // VR: checked
			return func(this);
		}

		/**
		 * In LoadBinary: reads a link ID from istr and gives its object at once, null for -1.
		 */
		[[nodiscard]] NiObject* ResolveLinkID()
		{
			using func_t = decltype(&NiStream::ResolveLinkID);
			static REL::Relocation<func_t> func{ REL::RelocationID(587257, 2270592) };  // VR: tested
			return func(this);
		}

		/**
		 * In LinkObject: the object of the next link ID ReadLinkID kept (linkIndex counts them), null for -1.
		 */
		[[nodiscard]] NiObject* GetObjectFromLinkID()
		{
			using func_t = decltype(&NiStream::GetObjectFromLinkID);
			static REL::Relocation<func_t> func{ REL::RelocationID(493636, 2270593) };  // VR: checked
			return func(this);
		}

		/**
		 * In LinkObject: the next count ReadMultipleLinkIDs kept (linkBlockIndex counts them).
		 */
		[[nodiscard]] std::uint32_t GetNumberOfLinkIDs()
		{
			using func_t = decltype(&NiStream::GetNumberOfLinkIDs);
			static REL::Relocation<func_t> func{ REL::RelocationID(1544142, 2270594) };  // VR: checked
			return func(this);
		}

		/**
		 * In LoadBinary: reads a string's index from istr and sets a_string to that entry of fixedStrings (empty for -1).
		 */
		void LoadFixedString(BSFixedString& a_string)
		{
			using func_t = decltype(&NiStream::LoadFixedString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1374106, 2270583) };  // VR: checked
			return func(this, a_string);
		}

		/**
		 * In SaveBinary: writes a_string's index in fixedStrings to ostr (-1 for an empty string).
		 */
		void SaveFixedString(const BSFixedString& a_string)
		{
			using func_t = decltype(&NiStream::SaveFixedString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1014994, 2270584) };  // VR: checked
			return func(this, a_string);
		}

		/**
		 * In LoadBinary: reads a length and that many characters from istr into a string the game allocates (null for
		 * length 0); the caller frees it.
		 */
		void LoadCString(char*& a_string)
		{
			using func_t = decltype(&NiStream::LoadCString);
			static REL::Relocation<func_t> func{ REL::RelocationID(949310, 2270581) };  // VR: checked
			return func(this, a_string);
		}

		/**
		 * In LoadBinary: reads a string as LoadCString does, into a_string.
		 */
		void LoadCStringAsFixedString(BSFixedString& a_string)
		{
			using func_t = decltype(&NiStream::LoadCStringAsFixedString);
			static REL::Relocation<func_t> func{ REL::RelocationID(217160, 2270585) };  // VR: checked
			return func(this, a_string);
		}

		/**
		 * In SaveBinary: writes a_string's length and characters to ostr (length 0 for null).
		 */
		void SaveCString(const char* a_string)
		{
			using func_t = decltype(&NiStream::SaveCString);
			static REL::Relocation<func_t> func{ REL::RelocationID(590316, 2270582) };  // VR: checked
			return func(this, a_string);
		}

		// members
		BSStreamHeader                                bsStreamHeader;             // 008
		BSTSmallArray<NiObjectGroup*, 4>              groups;                     // 1D0
		std::uint32_t                                 nifFileVersion;             // 200
		std::uint32_t                                 nifFileUserDefinedVersion;  // 204
		char                                          fileName[260];              // 208
		bool                                          saveLittleEndian;           // 30C
		bool                                          sourceIsLittleEndian;       // 30D
		NiSearchPath*                                 searchPath;                 // 310
		NiTLargeObjectArray<NiPointer<NiObject>>      objects;                    // 318
		NiTLargePrimitiveArray<std::uint32_t>         objectSizes;                // 338
		NiTLargeObjectArray<NiPointer<NiObject>>      topObjects;                 // 358
		NiTLargeObjectArray<BSFixedString>            fixedStrings;               // 378
		NiBinaryStream*                               istr;                       // 398
		NiBinaryStream*                               ostr;                       // 3A0
		std::uint32_t                                 linkIndex;                  // 3A8
		std::uint32_t                                 linkBlockIndex;             // 3AC
		NiTPointerMap<const NiObject*, std::uint32_t> registerMap;                // 3B0
		std::uint16_t                                 niAVObjectFlags;            // 3D0
		std::uint16_t                                 niTimeControllerFlags;      // 3D2
		std::uint16_t                                 niPropertyFlags;            // 3D4
		std::uint16_t                                 streamFlags;                // 3D6
		std::uint32_t                                 load;                       // 3D8
		std::uint32_t                                 link;                       // 3DC
		std::uint32_t                                 postLink;                   // 3E0
		char                                          lastLoadedRTTI[260];        // 3E4
		std::uint32_t                                 lastError;                  // 4E8
		char                                          lastErrorMessage[260];      // 4EC
		char                                          filePath[260];              // 5F0

	private:
		NiStream* ctor()
		{
			using func_t = decltype(&NiStream::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(275127, 2270568) };  // VR: verified
			return func(this);
		}

		void dtor()
		{
			using func_t = decltype(&NiStream::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1390885, 2270569) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(NiStream) == 0x6F8);

	/**
	 * A NiStream of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSStream :
		public NiStream  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSStream };
		static constexpr auto VTABLE{ VTABLE::BSStream };

		/**
		 * Loads the objects of a mesh file from an open stream; the name is for the error messages.
		 */
		[[nodiscard]] bool Load(const char* a_name, NiBinaryStream* a_stream)
		{
			using func_t = decltype(&BSStream::Load);
			static REL::Relocation<func_t> func{ REL::RelocationID(160035, 2276168) };  // VR: checked
			return func(this, a_name, a_stream);
		}

		// members
		std::uint8_t unk6F8[0x10];  // 6F8
	};
	static_assert(sizeof(BSStream) == 0x708);
}
