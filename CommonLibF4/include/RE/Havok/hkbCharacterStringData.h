#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	struct hkbAssetBundleStringData;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterStringData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterStringData };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterStringData };

		struct FileNameMeshNamePair
		{
		public:
			// members
			hkStringPtr fileName;  // 00
			hkStringPtr meshName;  // 08
		};
		static_assert(sizeof(FileNameMeshNamePair) == 0x10);

		// members
		hkArray<FileNameMeshNamePair>     skinNames;                           // 10
		hkArray<FileNameMeshNamePair>     boneAttachmentNames;                 // 20
		hkArray<hkbAssetBundleStringData> animationBundleNameData;             // 30
		hkArray<hkbAssetBundleStringData> animationBundleFilenameData;         // 40
		hkArray<hkStringPtr>              characterPropertyNames;              // 50
		hkArray<hkStringPtr>              retargetingSkeletonMapperFilenames;  // 60
		hkArray<hkStringPtr>              lodNames;                            // 70
		hkArray<hkStringPtr>              mirroredSyncPointSubstringsA;        // 80
		hkArray<hkStringPtr>              mirroredSyncPointSubstringsB;        // 90
		hkStringPtr                       name;                                // A0
		hkStringPtr                       rigName;                             // A8
		hkStringPtr                       ragdollName;                         // B0
		hkStringPtr                       behaviorFilename;                    // B8
		hkStringPtr                       luaScriptOnCharacterActivated;       // C0
		hkStringPtr                       luaScriptOnCharacterDeactivated;     // C8
		hkArray<hkStringPtr>              luaFiles;                            // D0
	};
	static_assert(sizeof(hkbCharacterStringData) == 0xE0);
}
