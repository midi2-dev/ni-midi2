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

#include <midi/flex_data_collector.h>

#include <midi/flex_data_message.h>

#include <string>

//-----------------------------------------------

TEST(flex_data_collector, constructor)
{
    using namespace midi;

    auto c = midi::flex_data_collector({});
}

//-----------------------------------------------

TEST(flex_data_collector, set_callback)
{
    using namespace midi;

    auto c = midi::flex_data_collector({});

    bool called = false;
    auto f      = [&called](const flex_data_collection&) { called = true; };
    c.set_callback(f);

    c.feed(make_flex_data_text_message(0, packet_format::complete, packet_address::group, 0, 0x01, 0x03, "Hello"));
    EXPECT_TRUE(called);
}

//-----------------------------------------------

TEST(flex_data_collector, complete_message_collect)
{
    using namespace midi;

    // text message
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ(packet_address::group, d.address);
            EXPECT_EQ(0u, d.channel);
            EXPECT_EQ(0x01u, d.statusBank);
            EXPECT_EQ(0x03u, d.status);
            EXPECT_EQ(12u, d.payload.size());
            EXPECT_EQ("Hello", flex_data_test_data::text_of(d));
        };

        auto c = midi::flex_data_collector{ cb };
        c.feed({ 0xD0100103, 0x48656C6C, 0x6F000000, 0 });

        EXPECT_TRUE(output_generated);
    }

    // set tempo message (non-text payload)
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ(packet_address::group, d.address);
            EXPECT_EQ(0x00u, d.statusBank);
            EXPECT_EQ(0x00u, d.status);
            EXPECT_EQ((flex_data_collection::data_type{ 0x02, 0xFA, 0xF0, 0x80, 0, 0, 0, 0, 0, 0, 0, 0 }), d.payload);
        };

        auto c = midi::flex_data_collector{ cb };
        c.feed(make_set_tempo_message(0, 50000000));

        EXPECT_TRUE(output_generated);
    }
}

//-----------------------------------------------

TEST(flex_data_collector, multi_packet_collect)
{
    using namespace midi;

    bool output_generated = false;
    auto cb               = [&](const flex_data_collection& d) {
        output_generated = true;
        EXPECT_EQ(packet_address::channel, d.address);
        EXPECT_EQ(5u, d.channel);
        EXPECT_EQ(0x02u, d.statusBank);
        EXPECT_EQ(0x01u, d.status);
        EXPECT_EQ(36u, d.payload.size());
        EXPECT_EQ("abcdefghijklmnopqrstuvwxy", flex_data_test_data::text_of(d));
    };

    auto c = midi::flex_data_collector{ cb };

    c.feed({ 0xD0450201, 0x61626364, 0x65666768, 0x696A6B6C });
    EXPECT_FALSE(output_generated);
    c.feed({ 0xD0850201, 0x6D6E6F70, 0x71727374, 0x75767778 });
    EXPECT_FALSE(output_generated);
    c.feed({ 0xD0C50201, 0x79000000, 0, 0 });
    EXPECT_TRUE(output_generated);
}

//-----------------------------------------------

TEST(flex_data_collector, interspersed_messages_ignored)
{
    using namespace midi;

    // system real time and jr clock messages may occur between the
    // packets of a flex data message (UMP specification section 7.5.2)
    bool output_generated = false;
    auto cb               = [&](const flex_data_collection& d) {
        output_generated = true;
        EXPECT_EQ("Hello World, Hello!", flex_data_test_data::text_of(d));
    };

    auto c = midi::flex_data_collector{ cb };

    c.feed({ 0xD0500103, 0x48656C6C, 0x6F20576F, 0x726C642C });
    c.feed(universal_packet{ 0x10F80000 }); // system clock
    c.feed(universal_packet{ 0x00104E20 }); // jr clock
    c.feed({ 0xD0D00103, 0x2048656C, 0x6C6F2100, 0 });

    EXPECT_TRUE(output_generated);
}

//-----------------------------------------------

TEST(flex_data_collector, exceptional_collect)
{
    using namespace midi;

    // a single end packet is ignored
    {
        auto cb = [&](const flex_data_collection&) { GTEST_FAIL(); };

        auto c = midi::flex_data_collector{ cb };
        c.feed({ 0xD0D00103, 0x2048656C, 0x6C6F2100, 0 });
    }

    // continue + end packets are ignored
    {
        auto cb = [&](const flex_data_collection&) { GTEST_FAIL(); };

        auto c = midi::flex_data_collector{ cb };
        c.feed({ 0xD0850201, 0x6D6E6F70, 0x71727374, 0x75767778 });
        c.feed({ 0xD0C50201, 0x79000000, 0, 0 });
    }

    // a new start packet discards the current incomplete message
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ("Hello World, Hello!", flex_data_test_data::text_of(d));
        };

        auto c = midi::flex_data_collector{ cb };

        c.feed({ 0xD0450201, 0x61626364, 0x65666768, 0x696A6B6C }); // start of another message

        c.feed({ 0xD0500103, 0x48656C6C, 0x6F20576F, 0x726C642C });
        c.feed({ 0xD0D00103, 0x2048656C, 0x6C6F2100, 0 });

        EXPECT_TRUE(output_generated);
    }

    // a complete packet discards the current incomplete message
    {
        unsigned calls = 0;
        auto     cb    = [&](const flex_data_collection& d) {
            ++calls;
            EXPECT_EQ("Hello", flex_data_test_data::text_of(d));
        };

        auto c = midi::flex_data_collector{ cb };

        c.feed({ 0xD0450201, 0x61626364, 0x65666768, 0x696A6B6C });
        c.feed({ 0xD0100103, 0x48656C6C, 0x6F000000, 0 });
        c.feed({ 0xD0C50201, 0x79000000, 0, 0 });

        EXPECT_EQ(1u, calls);
    }

    // continue / end packets with a different header than the start packet discard the message
    const universal_packet unrelated_packets[] = {
        { 0xD0840201, 0x6D6E6F70, 0x71727374, 0x75767778 }, // cont, other channel
        { 0xD0900201, 0x6D6E6F70, 0x71727374, 0x75767778 }, // cont, group address
        { 0xD0850101, 0x6D6E6F70, 0x71727374, 0x75767778 }, // cont, other status bank
        { 0xD0850202, 0x6D6E6F70, 0x71727374, 0x75767778 }, // cont, other status
        { 0xD0C40201, 0x79000000, 0, 0 },                   // end, other channel
        { 0xD0D00201, 0x79000000, 0, 0 },                   // end, group address
        { 0xD0C50101, 0x79000000, 0, 0 },                   // end, other status bank
        { 0xD0C50202, 0x79000000, 0, 0 },                   // end, other status
    };
    for (const auto& unrelated : unrelated_packets)
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ("Hello", flex_data_test_data::text_of(d));
        };

        auto c = midi::flex_data_collector{ cb };

        c.feed({ 0xD0450201, 0x61626364, 0x65666768, 0x696A6B6C });
        c.feed(unrelated);
        EXPECT_FALSE(output_generated);
        c.feed({ 0xD0C50201, 0x79000000, 0, 0 });
        EXPECT_FALSE(output_generated);

        // next message is collected
        c.feed({ 0xD0100103, 0x48656C6C, 0x6F000000, 0 });
        EXPECT_TRUE(output_generated);
    }

    // non flex data packets do not reset collection state
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ("Hello World, Hello!", flex_data_test_data::text_of(d));
        };

        auto c = midi::flex_data_collector{ cb };

        c.feed({ 0xD0500103, 0x48656C6C, 0x6F20576F, 0x726C642C });
        c.feed(universal_packet{ 0x20903C7F }); // midi1 note on
        c.feed({ 0xD0D00103, 0x2048656C, 0x6C6F2100, 0 });

        EXPECT_TRUE(output_generated);
    }
}

//-----------------------------------------------

TEST(flex_data_collector, group_address_ignores_channel_field)
{
    using namespace midi;

    // the reserved channel field of group addressed packets is ignored, even if it differs between packets
    bool output_generated = false;
    auto cb               = [&](const flex_data_collection& d) {
        output_generated = true;
        EXPECT_EQ(packet_address::group, d.address);
        EXPECT_EQ(0u, d.channel);
        EXPECT_EQ("Hello World, Hello!", flex_data_test_data::text_of(d));
    };

    auto c = midi::flex_data_collector{ cb };

    c.feed({ 0xD0530103, 0x48656C6C, 0x6F20576F, 0x726C642C });
    c.feed({ 0xD0D70103, 0x2048656C, 0x6C6F2100, 0 });

    EXPECT_TRUE(output_generated);
}

//-----------------------------------------------

TEST(flex_data_collector, limited_payload_size_collect)
{
    using namespace midi;

    // message within limit is collected
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ(24u, d.payload.size());
        };

        auto c = midi::flex_data_collector{ cb };
        c.set_max_payload_size(24);

        c.feed({ 0xD0500103, 0x48656C6C, 0x6F20576F, 0x726C642C });
        c.feed({ 0xD0D00103, 0x2048656C, 0x6C6F2100, 0 });

        EXPECT_TRUE(output_generated);
    }

    // message exceeding limit is discarded
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection&) { output_generated = true; };

        auto c = midi::flex_data_collector{ cb };
        c.set_max_payload_size(12);

        c.feed({ 0xD0500103, 0x48656C6C, 0x6F20576F, 0x726C642C });
        c.feed({ 0xD0D00103, 0x2048656C, 0x6C6F2100, 0 });

        EXPECT_FALSE(output_generated);

        // complete message is collected afterwards
        c.feed({ 0xD0100103, 0x48656C6C, 0x6F000000, 0 });
        EXPECT_TRUE(output_generated);
    }
}

//-----------------------------------------------

TEST(flex_data_collector, reset)
{
    using namespace midi;

    unsigned calls = 0;
    auto     cb    = [&](const flex_data_collection& d) {
        ++calls;
        EXPECT_EQ("Hello", flex_data_test_data::text_of(d));
    };

    auto c = midi::flex_data_collector{ cb };

    // reset discards the incomplete message, so the end packet is ignored
    c.feed({ 0xD0500103, 0x48656C6C, 0x6F20576F, 0x726C642C });
    c.reset();
    c.feed({ 0xD0D00103, 0x2048656C, 0x6C6F2100, 0 });
    EXPECT_EQ(0u, calls);

    // next message is collected
    c.feed({ 0xD0100103, 0x48656C6C, 0x6F000000, 0 });
    EXPECT_EQ(1u, calls);
}

//-----------------------------------------------

namespace {

// feeds a message of num_packets packets with 12 payload bytes each
void feed_flex_data_message(midi::flex_data_collector& c, size_t num_packets)
{
    using namespace midi;

    const universal_packet complete{ 0xD0100104, 0x78787878, 0x78787878, 0x78787878 };
    const universal_packet start{ 0xD0500104, 0x78787878, 0x78787878, 0x78787878 };
    const universal_packet cont{ 0xD0900104, 0x78787878, 0x78787878, 0x78787878 };
    const universal_packet end{ 0xD0D00104, 0x78787878, 0x78787878, 0x78787878 };

    if (num_packets == 1)
    {
        c.feed(complete);
        return;
    }

    c.feed(start);
    for (size_t i = 2; i < num_packets; ++i)
        c.feed(cont);
    c.feed(end);
}

} // namespace

//-----------------------------------------------

TEST(flex_data_collector, payload_size_limit_rounded_up_to_packets)
{
    using namespace midi;

    struct test_case
    {
        size_t limit;
        size_t accepted_packets;
    };

    // the limit is rounded up to a multiple of 12 bytes and is at least 12 bytes
    for (const auto& t : { test_case{ 0, 1 },
                           test_case{ 1, 1 },
                           test_case{ 11, 1 },
                           test_case{ 12, 1 },
                           test_case{ 13, 2 },
                           test_case{ 96, 8 },
                           test_case{ 100, 9 } })
    {
        size_t collected_payload_size = 0;
        auto   cb = [&](const flex_data_collection& d) { collected_payload_size = d.payload.size(); };

        auto c = midi::flex_data_collector{ cb };
        c.set_max_payload_size(t.limit);

        // message of accepted_packets packets is collected
        feed_flex_data_message(c, t.accepted_packets);
        EXPECT_EQ(t.accepted_packets * 12, collected_payload_size) << "limit " << t.limit;

        // message with one more packet is discarded
        collected_payload_size = 0;
        feed_flex_data_message(c, t.accepted_packets + 1);
        EXPECT_EQ(0u, collected_payload_size) << "limit " << t.limit;
    }
}

//-----------------------------------------------

TEST(flex_data_collector, spec_payload_size_limit)
{
    using namespace midi;

    const universal_packet start{ 0xD0500104, 0x78787878, 0x78787878, 0x78787878 };
    const universal_packet cont{ 0xD0900104, 0x78787878, 0x78787878, 0x78787878 };
    const universal_packet end{ 0xD0D00104, 0x78787878, 0x78787878, 0x78787878 };

    // a message of 32 packets is collected with the default limit and with a larger configured limit
    for (bool larger_limit : { false, true })
    {
        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ(flex_data_collection::max_payload_size, d.payload.size());
        };

        auto c = midi::flex_data_collector{ cb };
        if (larger_limit)
            c.set_max_payload_size(1000);

        c.feed(start);
        for (int i = 0; i < 30; ++i)
            c.feed(cont);
        c.feed(end);

        EXPECT_TRUE(output_generated);
    }

    // a message of 33 packets is discarded with the default limit and with a larger configured limit
    for (bool larger_limit : { false, true })
    {
        auto cb = [&](const flex_data_collection&) { GTEST_FAIL(); };

        auto c = midi::flex_data_collector{ cb };
        if (larger_limit)
            c.set_max_payload_size(1000);

        c.feed(start);
        for (int i = 0; i < 31; ++i)
            c.feed(cont);
        c.feed(end);
    }
}

//-----------------------------------------------

TEST(flex_data_collector, roundtrip)
{
    using namespace midi;

    for (const auto& text : { std::string{ "" },
                              std::string{ "Hello" },
                              std::string{ "Hello World!" },
                              std::string{ "Hello World, Hello!" },
                              std::string(flex_data_collection::max_payload_size, 'x') })
    {
        const flex_data_collection original{
            packet_address::group, 0, 0x01, 0x04, flex_data_test_data::payload_of(text)
        };

        bool output_generated = false;
        auto cb               = [&](const flex_data_collection& d) {
            output_generated = true;
            EXPECT_EQ(original.address, d.address);
            EXPECT_EQ(original.channel, d.channel);
            EXPECT_EQ(original.statusBank, d.statusBank);
            EXPECT_EQ(original.status, d.status);
            EXPECT_EQ(text, flex_data_test_data::text_of(d));
            EXPECT_EQ(0u, d.payload.size() % 12);
        };

        auto c = midi::flex_data_collector{ cb };

        for (const auto& p : as_flex_data_packets(original, 0x3))
        {
            c.feed(p);
        }

        EXPECT_TRUE(output_generated);
    }
}

//-----------------------------------------------
