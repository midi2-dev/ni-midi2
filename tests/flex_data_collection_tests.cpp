//
// Copyright (c) 2026 Native Instruments
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//

#include <gtest/gtest.h>

#include "flex_data_test_data.h"

#include <midi/flex_data_collection.h>

//-----------------------------------------------

TEST(flex_data_collection, constructors)
{
    using namespace midi;

    {
        flex_data_collection d;
        EXPECT_EQ(packet_address::channel, d.address);
        EXPECT_EQ(0u, d.channel);
        EXPECT_EQ(0u, d.statusBank);
        EXPECT_EQ(0u, d.status);
        EXPECT_TRUE(d.payload.empty());
    }

    {
        flex_data_collection d{ packet_address::group, 0, 0x01, 0x02 };
        EXPECT_EQ(packet_address::group, d.address);
        EXPECT_EQ(0u, d.channel);
        EXPECT_EQ(0x01u, d.statusBank);
        EXPECT_EQ(0x02u, d.status);
        EXPECT_TRUE(d.payload.empty());
    }

    {
        flex_data_collection d{ packet_address::channel, 5, 0x02, 0x01, flex_data_test_data::payload_of("Hello") };
        EXPECT_EQ(packet_address::channel, d.address);
        EXPECT_EQ(5u, d.channel);
        EXPECT_EQ(0x02u, d.statusBank);
        EXPECT_EQ(0x01u, d.status);
        EXPECT_EQ((flex_data_collection::data_type{ 'H', 'e', 'l', 'l', 'o' }), d.payload);
    }

    {
        flex_data_collection d{ packet_address::group, 0, 0x7F, 0x42, { 0x01, 0x02, 0x03 } };
        EXPECT_EQ((flex_data_collection::data_type{ 0x01, 0x02, 0x03 }), d.payload);
    }
}

//-----------------------------------------------

TEST(flex_data_collection, equality)
{
    using namespace midi;

    const flex_data_collection a{ packet_address::channel, 3, 0x02, 0x01, flex_data_test_data::payload_of("Hello") };

    EXPECT_EQ(a, a);
    EXPECT_EQ(
      a, (flex_data_collection{ packet_address::channel, 3, 0x02, 0x01, flex_data_test_data::payload_of("Hello") }));

    EXPECT_NE(a,
              (flex_data_collection{ packet_address::group, 0, 0x02, 0x01, flex_data_test_data::payload_of("Hello") }));
    EXPECT_NE(
      a, (flex_data_collection{ packet_address::channel, 4, 0x02, 0x01, flex_data_test_data::payload_of("Hello") }));
    EXPECT_NE(
      a, (flex_data_collection{ packet_address::channel, 3, 0x01, 0x01, flex_data_test_data::payload_of("Hello") }));
    EXPECT_NE(
      a, (flex_data_collection{ packet_address::channel, 3, 0x02, 0x02, flex_data_test_data::payload_of("Hello") }));
    EXPECT_NE(
      a, (flex_data_collection{ packet_address::channel, 3, 0x02, 0x01, flex_data_test_data::payload_of("hello") }));
}

//-----------------------------------------------

TEST(flex_data_collection, clear)
{
    using namespace midi;

    flex_data_collection d{ packet_address::channel, 3, 0x02, 0x01, flex_data_test_data::payload_of("Hello") };
    d.clear();

    EXPECT_EQ(d, flex_data_collection{});
}

//-----------------------------------------------

TEST(flex_data_collection, as_flex_data_packets)
{
    using namespace midi;

    // empty payload results in a single complete packet
    {
        const flex_data_collection d{ packet_address::group, 0, 0x01, 0x02 };

        const auto packets = as_flex_data_packets(d);

        ASSERT_EQ(1u, packets.size());
        EXPECT_EQ(universal_packet(0xD0100102, 0, 0, 0), packets[0]);
    }

    // short payload results in a single complete packet
    {
        const flex_data_collection d{ packet_address::group, 0, 0x01, 0x03, flex_data_test_data::payload_of("Hello") };

        const auto packets = as_flex_data_packets(d);

        ASSERT_EQ(1u, packets.size());
        EXPECT_EQ(universal_packet(0xD0100103, 0x48656C6C, 0x6F000000, 0), packets[0]);
    }

    // twelve payload bytes still fit into a single complete packet
    {
        const flex_data_collection d{
            packet_address::group, 0, 0x01, 0x03, flex_data_test_data::payload_of("Hello World!")
        };

        const auto packets = as_flex_data_packets(d);

        ASSERT_EQ(1u, packets.size());
        EXPECT_EQ(universal_packet(0xD0100103, 0x48656C6C, 0x6F20576F, 0x726C6421), packets[0]);
    }

    // longer payload is split into start / end packets
    {
        const flex_data_collection d{
            packet_address::group, 0, 0x01, 0x03, flex_data_test_data::payload_of("Hello World, Hello!")
        };

        const auto packets = as_flex_data_packets(d, 0x9);

        ASSERT_EQ(2u, packets.size());
        EXPECT_EQ(universal_packet(0xD9500103, 0x48656C6C, 0x6F20576F, 0x726C642C), packets[0]);
        EXPECT_EQ(universal_packet(0xD9D00103, 0x2048656C, 0x6C6F2100, 0), packets[1]);
    }

    // long payload is split into start / continue / end packets
    {
        const flex_data_collection d{
            packet_address::channel, 5, 0x02, 0x01, flex_data_test_data::payload_of("abcdefghijklmnopqrstuvwxy")
        };

        const auto packets = as_flex_data_packets(d);

        ASSERT_EQ(3u, packets.size());
        EXPECT_EQ(universal_packet(0xD0450201, 0x61626364, 0x65666768, 0x696A6B6C), packets[0]);
        EXPECT_EQ(universal_packet(0xD0850201, 0x6D6E6F70, 0x71727374, 0x75767778), packets[1]);
        EXPECT_EQ(universal_packet(0xD0C50201, 0x79000000, 0, 0), packets[2]);
    }

    // maximum payload size results in 32 packets
    {
        const flex_data_collection d{ packet_address::group,
                                      0,
                                      0x01,
                                      0x04,
                                      flex_data_collection::data_type(flex_data_collection::max_payload_size, 'x') };

        const auto packets = as_flex_data_packets(d);

        ASSERT_EQ(32u, packets.size());
        EXPECT_EQ(packet_format::start, flex_data_message_view{ packets.front() }.format());
        EXPECT_EQ(packet_format::end, flex_data_message_view{ packets.back() }.format());
    }
}

//-----------------------------------------------
