#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/Archive2.h"
#include "Runtimes.h"

// The offsets are read off the exes: Index's in the functions that use its arrays (1.10.984 and 1.11.240 2269287,
// 2269308 to 2269311, 2269342), the streams' in their constructors (ReaderStream 2269276, VR 0x1BEF7D0;
// AsyncReaderStream 1110612, 4491611, VR 0x1BF3400) and in 2269347, which destroys an AsyncReaderStream.
namespace
{
	using Tests::forGame;
	using Tests::offsetOf;
}

TEST_CASE("Archive2::Index: GetMember gives the running game's offsets", "[RE][Archive2]")
{
	using RE::BSResource::Archive2::Index;

	// 1.11.x has room for 1024 data files, the others for 256
	CHECK(offsetOf<Index>(&Index::nameTable) == 0x10);
	CHECK(offsetOf<Index>(&Index::dataFiles) == 0x30);
	CHECK(offsetOf<Index>(&Index::asyncDataFiles) == forGame(0x830, 0x830, 0x2030, 0x830));
	CHECK(offsetOf<Index>(&Index::dataFileNameIDs) == forGame(0x1030, 0x1030, 0x4030, 0x1030));
	CHECK(offsetOf<Index>(&Index::dataFileCount) == forGame(0x1C30, 0x1C30, 0x7030, 0x1C30));
	CHECK(offsetOf<Index>(&Index::tr) == forGame(0x1C38, 0x1C38, 0x7038, 0x1C38));
	CHECK(offsetOf<Index>(&Index::lock) == forGame(0x1C58, 0x1C58, 0x7058, 0x1C58));
}

TEST_CASE("Archive2::ReaderStream: GetMember gives the running game's offsets", "[RE][Archive2]")
{
	using RE::BSResource::Archive2::ReaderStream;

	CHECK(offsetOf<ReaderStream>(&ReaderStream::source) == forGame(0x10, 0x10, 0x18, 0x10));
	CHECK(offsetOf<ReaderStream>(&ReaderStream::standardCtx) == forGame(0x18, 0x18, 0x20, 0x18));
	CHECK(offsetOf<ReaderStream>(&ReaderStream::startOffset) == forGame(0x20, 0x20, 0x28, 0x20));
	CHECK(offsetOf<ReaderStream>(&ReaderStream::name) == forGame(0x28, 0x28, 0x30, 0x28));
	CHECK(offsetOf<ReaderStream>(&ReaderStream::currentRelativeOffset) == forGame(0x30, 0x30, 0x38, 0x30));
	CHECK(offsetOf<ReaderStream>(&ReaderStream::flags) == forGame(0x3C, 0x3C, 0x44, 0x3C));
}

TEST_CASE("AsyncStream, Archive2::AsyncReaderStream: GetMember gives the running game's offsets", "[RE][Archive2]")
{
	using RE::BSResource::AsyncStream;
	using RE::BSResource::Archive2::AsyncReaderStream;

	CHECK(offsetOf<AsyncStream>(&AsyncStream::minPacketSize) == forGame(0x10, 0x10, 0x18, 0x10));
	CHECK(offsetOf<AsyncReaderStream>(&AsyncStream::minPacketSize) == forGame(0x10, 0x10, 0x18, 0x10));
	CHECK(offsetOf<AsyncReaderStream>(&AsyncReaderStream::source) == forGame(0x18, 0x18, 0x20, 0x18));
	CHECK(offsetOf<AsyncReaderStream>(&AsyncReaderStream::startOffset) == forGame(0x20, 0x20, 0x28, 0x20));
	CHECK(offsetOf<AsyncReaderStream>(&AsyncReaderStream::currentBuffer) == forGame(0x28, 0x28, 0x30, 0x28));
	CHECK(offsetOf<AsyncReaderStream>(&AsyncReaderStream::nameText) == forGame(0x30, 0x30, 0x38, 0x30));
}
