#pragma once

namespace RE
{
	struct hkPackfileHeader
	{
	public:
		// members
		std::int32_t  magic[2];                        // 00
		std::int32_t  userTag;                         // 08
		std::int32_t  fileVersion;                     // 0C
		std::uint8_t  layoutRules[4];                  // 10
		std::int32_t  numSections;                     // 14
		std::int32_t  contentsSectionIndex;            // 18
		std::int32_t  contentsSectionOffset;           // 1C
		std::int32_t  contentsClassNameSectionIndex;   // 20
		std::int32_t  contentsClassNameSectionOffset;  // 24
		char          contentsVersion[16];             // 28
		std::int32_t  flags;                           // 38
		std::uint16_t maxpredicate;                    // 3C
		std::uint16_t predicateArraySizePlusPadding;   // 3E
	};
	static_assert(sizeof(hkPackfileHeader) == 0x40);

	struct hkPackfileSectionHeader
	{
	public:
		// members
		char         sectionTag[19];       // 00
		char         nullByte;             // 13
		std::int32_t absoluteDataStart;    // 14
		std::int32_t localFixupsOffset;    // 18
		std::int32_t globalFixupsOffset;   // 1C
		std::int32_t virtualFixupsOffset;  // 20
		std::int32_t exportsOffset;        // 24
		std::int32_t importsOffset;        // 28
		std::int32_t endOffset;            // 2C
		std::int32_t pad[4];               // 30
	};
	static_assert(sizeof(hkPackfileSectionHeader) == 0x40);
}
