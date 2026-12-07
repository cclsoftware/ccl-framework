//************************************************************************************************
//
// This file is part of Crystal Class Library (R)
// Copyright (c) 2026 CCL Software Licensing GmbH.
// All Rights Reserved.
//
// Licensed for use under either:
//  1. a Commercial License provided by CCL Software Licensing GmbH, or
//  2. GNU Affero General Public License v3.0 (AGPLv3).
//
// You must choose and comply with one of the above licensing options.
// For more information, please visit ccl.dev.
//
// Filename    : jsontest.cpp
// Description : Unit tests for JSON parsing
//
//************************************************************************************************

#include "ccl/base/unittest.h"
#include "ccl/base/storage/attributes.h"
#include "ccl/base/storage/jsonarchive.h"

#include "ccl/public/base/memorystream.h"

using namespace CCL;

//************************************************************************************************
// JsonStringValueTest
//************************************************************************************************

class JsonStringValueTest: public Test
{
protected:
	MemoryStream stream;
	Attributes attributes;

	/** Arrange: write raw JSON bytes (UTF-8) to the input stream. */
	void setJson (CString json)
	{
		stream.write (json, static_cast<int> (json.length ()));
		stream.rewind ();
	}
};

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, EscapedBmpCharacterIsDecoded)
{
	setJson ("{\"value\": \"\\u00e9\"}"); // é

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT (result);
	String value = attributes.getString ("value");
	CCL_TEST_ASSERT_EQUAL (1, value.length ());
	CCL_TEST_ASSERT_EQUAL (0x00E9, value.at (0));
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, EscapedSurrogatePairIsDecodedAsOneCodePoint)
{
	setJson ("{\"value\": \"\\ud83d\\ude00\"}"); // U+1F600
	
	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT (result);
	String value = attributes.getString ("value");
	CCL_TEST_ASSERT_EQUAL (2, value.length ());
	CCL_TEST_ASSERT_EQUAL (0xD83D, value.at (0));
	CCL_TEST_ASSERT_EQUAL (0xDE00, value.at (1));
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, EscapedSurrogatePairIsEncodedAsFourByteUtf8)
{
	setJson ("{\"value\": \"\\ud83d\\ude00\"}"); // U+1F600

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT (result);
	MutableCString utf8 (attributes.getString ("value"), Text::kUTF8);
	CCL_TEST_ASSERT_EQUAL (4, utf8.length ());
	CCL_TEST_ASSERT_EQUAL (0, ::strcmp ("\xF0\x9F\x98\x80", utf8.str ()));
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, EscapedSurrogatePairBetweenAsciiCharactersIsDecoded)
{
	setJson ("{\"value\": \"a\\ud83d\\ude00b\"}");

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT (result);
	String value = attributes.getString ("value");
	CCL_TEST_ASSERT_EQUAL (4, value.length ());
	CCL_TEST_ASSERT_EQUAL ('a', value.at (0));
	CCL_TEST_ASSERT_EQUAL (0xD83D, value.at (1));
	CCL_TEST_ASSERT_EQUAL (0xDE00, value.at (2));
	CCL_TEST_ASSERT_EQUAL ('b', value.at (3));
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, RawUtf8SupplementaryCharacterIsDecoded)
{
	setJson ("{\"value\": \"\xF0\x9F\x98\x80\"}"); // U+1F600 as raw UTF-8

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT (result);
	String value = attributes.getString ("value");
	CCL_TEST_ASSERT_EQUAL (2, value.length ());
	CCL_TEST_ASSERT_EQUAL (0xD83D, value.at (0));
	CCL_TEST_ASSERT_EQUAL (0xDE00, value.at (1));
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, LoneHighSurrogateIsRejected)
{
	setJson ("{\"value\": \"\\ud83d\"}");

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT_FALSE (result);
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, LoneLowSurrogateIsRejected)
{
	setJson ("{\"value\": \"\\ude00\"}");

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT_FALSE (result);
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, HighSurrogateFollowedByNonEscapeIsRejected)
{
	setJson ("{\"value\": \"\\ud83dx\"}");

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT_FALSE (result);
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, HighSurrogateFollowedByEscapedBmpCharacterIsRejected)
{
	setJson ("{\"value\": \"\\ud83d\\u0041\"}");

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT_FALSE (result);
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, EscapedNullCharacterIsReplaced)
{
	setJson ("{\"value\": \"a\\u0000b\"}");

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT (result);
	String value = attributes.getString ("value");
	CCL_TEST_ASSERT_EQUAL (3, value.length ());
	CCL_TEST_ASSERT_EQUAL ('a', value.at (0));
	CCL_TEST_ASSERT_EQUAL (0xFFFD, value.at (1));
	CCL_TEST_ASSERT_EQUAL ('b', value.at (2));
}

//////////////////////////////////////////////////////////////////////////////////////////////////

CCL_TEST_F (JsonStringValueTest, InvalidUtf8ByteIsReplaced)
{
	setJson ("{\"value\": \"a\x80" "b\"}"); // stray continuation byte (invalid UTF-8)

	bool result = JsonUtils::parse (attributes, stream);

	CCL_TEST_ASSERT (result);
	String value = attributes.getString ("value");
	CCL_TEST_ASSERT_EQUAL (3, value.length ());
	CCL_TEST_ASSERT_EQUAL ('a', value.at (0));
	CCL_TEST_ASSERT_EQUAL (0xFFFD, value.at (1));
	CCL_TEST_ASSERT_EQUAL ('b', value.at (2));
}
