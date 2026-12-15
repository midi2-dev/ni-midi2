//
// Copyright (c) 2023 Native Instruments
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

#include <midi/stream_message.h>
#include <midi/universal_sysex.h>

#include <vector>

//-----------------------------------------------

class stream_message : public ::testing::Test
{
  public:
};

//-----------------------------------------------

TEST_F(stream_message, constructors)
{
    using namespace midi;

    {
        constexpr midi::stream_message m;

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0000000u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_discovery, m.status());
    }

    {
        const midi::stream_message m{ stream_status::endpoint_info };

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0010000u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_info, m.status());
    }

    {
        constexpr midi::stream_message m{ stream_status::function_block_name, packet_format::cont };

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF8120000u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::cont, m.format());
        EXPECT_EQ(stream_status::function_block_name, m.status());
    }

    {
        const midi::stream_message m{ stream_status::product_instance_id, packet_format::start };

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF4040000u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::start, m.format());
        EXPECT_EQ(stream_status::product_instance_id, m.status());
    }

    {
        constexpr midi::stream_message m{ stream_status::endpoint_name, packet_format::end };

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xFC030000u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::end, m.format());
        EXPECT_EQ(stream_status::endpoint_name, m.status());
    }
}

//-----------------------------------------------

TEST_F(stream_message, set_format)
{
    using namespace midi;

    {
        midi::stream_message m;
        m.set_format(packet_format::end);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xFC000000u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::end, m.format());
        EXPECT_EQ(stream_status::endpoint_discovery, m.status());
    }
}

//-----------------------------------------------

TEST_F(stream_message, endpoint_discovery)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_endpoint_discovery_message(discovery_filter::endpoint_all);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0000101u, m.data[0]);
        EXPECT_EQ(0x0000001Fu, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_discovery, m.status());

        EXPECT_TRUE(as_endpoint_discovery_view(m));

        auto v = endpoint_discovery_view{ m };
        EXPECT_EQ(1u, v.ump_version_major());
        EXPECT_EQ(1u, v.ump_version_minor());
        EXPECT_EQ(0x0101u, v.ump_version());
        EXPECT_EQ(discovery_filter::endpoint_all, v.filter());
    }

    {
        const midi::stream_message m = make_endpoint_discovery_message(discovery_filter::endpoint_name, 2, 3);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0000203u, m.data[0]);
        EXPECT_EQ(0x00000004u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_discovery, m.status());

        EXPECT_TRUE(as_endpoint_discovery_view(m));

        auto v = endpoint_discovery_view(m);
        EXPECT_EQ(2u, v.ump_version_major());
        EXPECT_EQ(3u, v.ump_version_minor());
        EXPECT_EQ(0x0203u, v.ump_version());
        EXPECT_EQ(discovery_filter::endpoint_name, v.filter());
    }
}

//-----------------------------------------------

TEST_F(stream_message, endpoint_discovery_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m =
          make_endpoint_discovery_message(discovery_filter::endpoint_name, 2, 3);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_endpoint_discovery_view(m));

        constexpr auto v = endpoint_discovery_view(m);
        EXPECT_EQ(2u, v.ump_version_major());
        EXPECT_EQ(3u, v.ump_version_minor());
        EXPECT_EQ(0x0203u, v.ump_version());
        EXPECT_EQ(discovery_filter::endpoint_name, v.filter());

        EXPECT_FALSE(v.requests_info());
        EXPECT_FALSE(v.requests_device_identity());
        EXPECT_TRUE(v.requests_name());
        EXPECT_FALSE(v.requests_product_instance_id());
        EXPECT_FALSE(v.requests_stream_configuration());
    }

    {
        static const midi::stream_message m =
          make_endpoint_discovery_message(discovery_filter::device_identity + discovery_filter::endpoint_name);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_endpoint_discovery_view(m));

        const auto v = endpoint_discovery_view(m);
        EXPECT_EQ(1u, v.ump_version_major());
        EXPECT_EQ(1u, v.ump_version_minor());
        EXPECT_EQ(0x0101u, v.ump_version());
        EXPECT_EQ(discovery_filter::device_identity + discovery_filter::endpoint_name, v.filter());

        EXPECT_FALSE(v.requests_info());
        EXPECT_TRUE(v.requests_device_identity());
        EXPECT_TRUE(v.requests_name());
        EXPECT_FALSE(v.requests_product_instance_id());
        EXPECT_FALSE(v.requests_stream_configuration());
    }

    {
        const midi::stream_message m = make_endpoint_discovery_message(discovery_filter::endpoint_info);
        const auto                 v = endpoint_discovery_view(m);

        EXPECT_TRUE(v.requests_info());
        EXPECT_FALSE(v.requests_device_identity());
        EXPECT_FALSE(v.requests_name());
        EXPECT_FALSE(v.requests_product_instance_id());
        EXPECT_FALSE(v.requests_stream_configuration());
    }

    {
        const midi::stream_message m = make_endpoint_discovery_message(discovery_filter::product_instance_id);
        const auto                 v = endpoint_discovery_view(m);

        EXPECT_FALSE(v.requests_info());
        EXPECT_FALSE(v.requests_device_identity());
        EXPECT_FALSE(v.requests_name());
        EXPECT_TRUE(v.requests_product_instance_id());
        EXPECT_FALSE(v.requests_stream_configuration());
    }

    {
        const midi::stream_message m = make_endpoint_discovery_message(discovery_filter::stream_configuration);
        const auto                 v = endpoint_discovery_view(m);

        EXPECT_FALSE(v.requests_info());
        EXPECT_FALSE(v.requests_device_identity());
        EXPECT_FALSE(v.requests_name());
        EXPECT_FALSE(v.requests_product_instance_id());
        EXPECT_TRUE(v.requests_stream_configuration());
    }

    {
        EXPECT_FALSE(as_endpoint_discovery_view(make_endpoint_info_message(3, false, 0x3, 0x0)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, endpoint_info)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_endpoint_info_message(3, false, 0x3, 0x0);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0010101u, m.data[0]);
        EXPECT_EQ(0x03000300u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_info, m.status());

        EXPECT_TRUE(as_endpoint_info_view(m));

        auto v = endpoint_info_view{ m };
        EXPECT_EQ(1u, v.ump_version_major());
        EXPECT_EQ(1u, v.ump_version_minor());
        EXPECT_EQ(0x0101u, v.ump_version());
        EXPECT_EQ(3u, v.num_function_blocks());
        EXPECT_FALSE(v.static_function_blocks());
        EXPECT_EQ(0x3u, v.protocols());
        EXPECT_EQ(0x0u, v.extensions());
    }

    {
        const midi::stream_message m = make_endpoint_info_message(1, true, 0x1, 0x2, 2, 3);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0010203u, m.data[0]);
        EXPECT_EQ(0x81000102u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_info, m.status());

        EXPECT_TRUE(as_endpoint_info_view(m));

        auto v = endpoint_info_view{ m };
        EXPECT_EQ(2u, v.ump_version_major());
        EXPECT_EQ(3u, v.ump_version_minor());
        EXPECT_EQ(0x0203u, v.ump_version());
        EXPECT_EQ(1u, v.num_function_blocks());
        EXPECT_TRUE(v.static_function_blocks());
        EXPECT_EQ(1u, v.protocols());
        EXPECT_EQ(2u, v.extensions());
    }

    {
        const midi::stream_message m = make_endpoint_info_message(0, false, 0x2, 0x1);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0010101u, m.data[0]);
        EXPECT_EQ(0x00000201u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_info, m.status());

        EXPECT_TRUE(as_endpoint_info_view(m));

        auto v = endpoint_info_view{ m };
        EXPECT_EQ(1u, v.ump_version_major());
        EXPECT_EQ(1u, v.ump_version_minor());
        EXPECT_EQ(0x0101u, v.ump_version());
        EXPECT_EQ(0u, v.num_function_blocks());
        EXPECT_FALSE(v.static_function_blocks());
        EXPECT_EQ(2u, v.protocols());
        EXPECT_EQ(1u, v.extensions());
    }
}

//-----------------------------------------------

TEST_F(stream_message, endpoint_info_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m = make_endpoint_info_message(0, false, 0x2, 0x1);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_endpoint_info_view(m));

        constexpr auto v = endpoint_info_view{ m };
        EXPECT_EQ(1u, v.ump_version_major());
        EXPECT_EQ(1u, v.ump_version_minor());
        EXPECT_EQ(0x0101u, v.ump_version());
        EXPECT_EQ(0u, v.num_function_blocks());
        EXPECT_FALSE(v.static_function_blocks());
        EXPECT_EQ(2u, v.protocols());
        EXPECT_EQ(1u, v.extensions());
    }

    {
        static const midi::stream_message m = make_endpoint_info_message(4, true, 0x3, 0x3, 0x01, 0x02);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_endpoint_info_view(m));

        const auto v = endpoint_info_view{ m };
        EXPECT_EQ(1u, v.ump_version_major());
        EXPECT_EQ(2u, v.ump_version_minor());
        EXPECT_EQ(0x0102u, v.ump_version());
        EXPECT_EQ(4u, v.num_function_blocks());
        EXPECT_TRUE(v.static_function_blocks());
        EXPECT_EQ(3u, v.protocols());
        EXPECT_EQ(3u, v.extensions());
    }

    {
        EXPECT_FALSE(as_endpoint_info_view(make_endpoint_discovery_message(0x03)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, device_identity)
{
    using namespace midi;

    {
        constexpr device_identity      identity{ midi::manufacturer::native_instruments, 0x1730, 49, 0x00010005 };
        constexpr midi::stream_message m = make_device_identity_message(identity);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0020000u, m.data[0]);
        EXPECT_EQ(0x00002109u, m.data[1]);
        EXPECT_EQ(0x302E3100u, m.data[2]);
        EXPECT_EQ(0x05000400u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::device_identity, m.status());

        EXPECT_TRUE(as_device_identity_view(m));

        auto       v          = device_identity_view{ m };
        const auto v_identity = v.identity();
        EXPECT_EQ(identity.manufacturer, v_identity.manufacturer);
        EXPECT_EQ(identity.family, v_identity.family);
        EXPECT_EQ(identity.model, v_identity.model);
        EXPECT_EQ(identity.revision, v_identity.revision);
    }

    {
        constexpr device_identity  identity{ midi::manufacturer::kurzweil, 0x2431, 0x2721, 0x04C23A56 };
        const midi::stream_message m = make_device_identity_message(identity);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0020000u, m.data[0]);
        EXPECT_EQ(0x00070000u, m.data[1]);
        EXPECT_EQ(0x3148214Eu, m.data[2]);
        EXPECT_EQ(0x56740826u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::device_identity, m.status());

        EXPECT_TRUE(as_device_identity_view(m));

        auto       v          = device_identity_view{ m };
        const auto v_identity = v.identity();
        EXPECT_EQ(identity.manufacturer, v_identity.manufacturer);
        EXPECT_EQ(identity.family, v_identity.family);
        EXPECT_EQ(identity.model, v_identity.model);
        EXPECT_EQ(identity.revision, v_identity.revision);
    }
}

//-----------------------------------------------

TEST_F(stream_message, device_identity_view)
{
    using namespace midi;

    {
        static constexpr device_identity identity{ midi::manufacturer::native_instruments, 0x1730, 49, 0x00010005 };
        static constexpr midi::stream_message m = make_device_identity_message(identity);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_device_identity_view(m));

        constexpr auto v          = device_identity_view{ m };
        constexpr auto v_identity = v.identity();
        EXPECT_EQ(identity.manufacturer, v_identity.manufacturer);
        EXPECT_EQ(identity.family, v_identity.family);
        EXPECT_EQ(identity.model, v_identity.model);
        EXPECT_EQ(identity.revision, v_identity.revision);
    }

    {
        EXPECT_FALSE(as_device_identity_view(make_endpoint_discovery_message(0x03)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, device_identity_consistency)
{
    using namespace midi;

    auto identity_from_sysex = [](const device_identity& i) {
        sysex7 s{ midi::manufacturer::universal_non_realtime };
        s.add_device_identity(i);
        return s.make_device_identity(0);
    };
    auto from_identity_reply = [](const device_identity& i) {
        const auto m = midi::universal_sysex::make_identity_reply(i);
        auto       v = midi::universal_sysex::identity_reply_view{ m };
        return v.identity();
    };

    {
        for (uint14_t f = 0; f < 0x3FFFu; ++f)
        {
            const device_identity a{ midi::manufacturer::native_instruments, f, 0, 0 };
            const device_identity b = device_identity_view{ make_device_identity_message(a) }.identity();
            const device_identity c = identity_from_sysex(b);
            const device_identity d = from_identity_reply(a);
            EXPECT_EQ(a.family, b.family);
            EXPECT_EQ(b.family, c.family);
            EXPECT_EQ(c.family, d.family);
            EXPECT_EQ(d.family, a.family);
        }

        for (uint14_t m = 0; m < 0x3FFFu; ++m)
        {
            const device_identity a{ midi::manufacturer::native_instruments, 0, m, 0 };
            const device_identity b = device_identity_view{ make_device_identity_message(a) }.identity();
            const device_identity c = identity_from_sysex(b);
            const device_identity d = from_identity_reply(a);
            EXPECT_EQ(a.model, b.model);
            EXPECT_EQ(b.model, c.model);
            EXPECT_EQ(c.model, d.model);
            EXPECT_EQ(d.model, a.model);
        }

        for (uint28_t r = 0; r < 0x0FFFFFFFu; r += 177)
        {
            const device_identity a{ midi::manufacturer::native_instruments, 0, 0, r };
            const device_identity b = device_identity_view{ make_device_identity_message(a) }.identity();
            const device_identity c = identity_from_sysex(b);
            const device_identity d = from_identity_reply(a);
            EXPECT_EQ(a.revision, b.revision);
            EXPECT_EQ(b.revision, c.revision);
            EXPECT_EQ(c.revision, d.revision);
            EXPECT_EQ(d.revision, a.revision);
        }
    }
}

//-----------------------------------------------

TEST_F(stream_message, endpoint_name)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_endpoint_name_message(packet_format::complete, "A short name");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0030000u + ('A' << 8) + ' ', m.data[0]);
        EXPECT_EQ(0u + ('s' << 24) + ('h' << 16) + ('o' << 8) + 'r', m.data[1]);
        EXPECT_EQ(0u + ('t' << 24) + (' ' << 16) + ('n' << 8) + 'a', m.data[2]);
        EXPECT_EQ(0u + ('m' << 24) + ('e' << 16), m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::endpoint_name, m.status());

        EXPECT_TRUE(as_endpoint_name_view(m));

        auto v = endpoint_name_view{ m };
        EXPECT_EQ(packet_format::complete, v.format());
        EXPECT_EQ(v.payload(), "A short name");
    }

    //  1             2             3             4
    // "A very long device name in three packets"
    {
        const midi::stream_message m = make_endpoint_name_message(packet_format::start, "A very long de");

        EXPECT_EQ(0xF4030000u + ('A' << 8) + ' ', m.data[0]);
        EXPECT_EQ(0u + ('v' << 24) + ('e' << 16) + ('r' << 8) + 'y', m.data[1]);
        EXPECT_EQ(0u + (' ' << 24) + ('l' << 16) + ('o' << 8) + 'n', m.data[2]);
        EXPECT_EQ(0u + ('g' << 24) + (' ' << 16) + ('d' << 8) + 'e', m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::start, m.format());
        EXPECT_EQ(stream_status::endpoint_name, m.status());

        EXPECT_TRUE(as_endpoint_name_view(m));

        auto v = endpoint_name_view{ m };
        EXPECT_EQ(packet_format::start, v.format());
        EXPECT_EQ(v.payload(), "A very long de");
    }

    {
        constexpr midi::stream_message m = make_endpoint_name_message(packet_format::cont, "vice name in t");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF8030000u + ('v' << 8) + 'i', m.data[0]);
        EXPECT_EQ(0u + ('c' << 24) + ('e' << 16) + (' ' << 8) + 'n', m.data[1]);
        EXPECT_EQ(0u + ('a' << 24) + ('m' << 16) + ('e' << 8) + ' ', m.data[2]);
        EXPECT_EQ(0u + ('i' << 24) + ('n' << 16) + (' ' << 8) + 't', m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::cont, m.format());
        EXPECT_EQ(stream_status::endpoint_name, m.status());

        EXPECT_TRUE(as_endpoint_name_view(m));

        auto v = endpoint_name_view{ m };
        EXPECT_EQ(packet_format::cont, v.format());
        EXPECT_EQ(v.payload(), "vice name in t");
    }

    {
        const midi::stream_message m = make_endpoint_name_message(packet_format::end, "hree packets");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xFC030000u + ('h' << 8) + 'r', m.data[0]);
        EXPECT_EQ(0u + ('e' << 24) + ('e' << 16) + (' ' << 8) + 'p', m.data[1]);
        EXPECT_EQ(0u + ('a' << 24) + ('c' << 16) + ('k' << 8) + 'e', m.data[2]);
        EXPECT_EQ(0u + ('t' << 24) + ('s' << 16), m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::end, m.format());
        EXPECT_EQ(stream_status::endpoint_name, m.status());

        EXPECT_TRUE(as_endpoint_name_view(m));

        auto v = endpoint_name_view{ m };
        EXPECT_EQ(packet_format::end, v.format());
        EXPECT_EQ(v.payload(), "hree packets");
    }
}

//-----------------------------------------------

TEST_F(stream_message, endpoint_name_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m = make_endpoint_name_message(packet_format::cont, "vice name in t");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_endpoint_name_view(m));

        constexpr auto v = endpoint_name_view{ m };
        EXPECT_EQ(packet_format::cont, v.format());
        EXPECT_EQ(v.payload(), "vice name in t");
    }

    {
        static const midi::stream_message m = make_endpoint_name_message(packet_format::complete, "A Name");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_endpoint_name_view(m));

        const auto v = endpoint_name_view{ m };
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(v.payload(), "A Name");
    }

    {
        EXPECT_FALSE(as_endpoint_name_view(make_endpoint_info_message(4, true, 0x3, 0x3, 0x01, 0x02)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, send_endpoint_name)
{
    using namespace midi;

    auto run_test = [](std::string_view name) {
        size_t      number_of_packets = 0;
        std::string resulting_name;
        send_endpoint_name(name, [&](const midi::universal_packet& p) {
            auto msg = as_endpoint_name_view(p);
            EXPECT_TRUE(msg);
            if (msg)
            {
                ++number_of_packets;
                resulting_name.append(msg->payload());
            }
        });

        EXPECT_EQ(resulting_name, name);
        return number_of_packets;
    };

    EXPECT_EQ(1u, run_test("short name"));
    EXPECT_EQ(2u, run_test("A reasonably long name"));
    EXPECT_EQ(3u, run_test("A pretty long name that needs 3 packets"));
    EXPECT_EQ(4u, run_test("An even longer name that needs four packets"));
}

//-----------------------------------------------

TEST_F(stream_message, product_instance_id)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_product_instance_id_message(packet_format::complete, "14AD4C5HE5EA9F");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0040000u + ('1' << 8) + '4', m.data[0]);
        EXPECT_EQ(0u + ('A' << 24) + ('D' << 16) + ('4' << 8) + 'C', m.data[1]);
        EXPECT_EQ(0u + ('5' << 24) + ('H' << 16) + ('E' << 8) + '5', m.data[2]);
        EXPECT_EQ(0u + ('E' << 24) + ('A' << 16) + ('9' << 8) + 'F', m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::product_instance_id, m.status());

        EXPECT_TRUE(as_product_instance_id_view(m));

        auto v = product_instance_id_view{ m };
        EXPECT_EQ(packet_format::complete, v.format());
        EXPECT_EQ(v.payload(), "14AD4C5HE5EA9F");
    }

    {
        const midi::stream_message m = make_product_instance_id_message(packet_format::complete, "14AD4C5HE5EA9F");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0040000u + ('1' << 8) + '4', m.data[0]);
        EXPECT_EQ(0u + ('A' << 24) + ('D' << 16) + ('4' << 8) + 'C', m.data[1]);
        EXPECT_EQ(0u + ('5' << 24) + ('H' << 16) + ('E' << 8) + '5', m.data[2]);
        EXPECT_EQ(0u + ('E' << 24) + ('A' << 16) + ('9' << 8) + 'F', m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::product_instance_id, m.status());
    }
}

//-----------------------------------------------

TEST_F(stream_message, product_instance_id_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m =
          make_product_instance_id_message(packet_format::complete, "14AD4C5HE5EA9F");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_product_instance_id_view(m));

        constexpr auto v = product_instance_id_view{ m };
        EXPECT_EQ(packet_format::complete, v.format());
        EXPECT_EQ(v.payload(), "14AD4C5HE5EA9F");
    }

    {
        static const midi::stream_message m = make_product_instance_id_message(packet_format::complete, "ABCDE");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_product_instance_id_view(m));

        const auto v = product_instance_id_view{ m };
        EXPECT_EQ(packet_format::complete, v.format());
        EXPECT_EQ(v.payload(), "ABCDE");
    }

    {
        EXPECT_FALSE(as_product_instance_id_view(make_endpoint_name_message(packet_format::cont, "vice name in t")));
    }
}

//-----------------------------------------------

TEST_F(stream_message, send_product_instance_id)
{
    using namespace midi;

    auto run_test = [](std::string_view pid, std::optional<std::string_view> expected_pid = std::nullopt) {
        std::vector<packet_format> formats;
        std::string                resulting_pid;
        send_product_instance_id(pid, [&](const midi::universal_packet& p) {
            auto msg = as_product_instance_id_view(p);
            EXPECT_TRUE(msg);
            if (msg)
            {
                formats.push_back(msg->format());
                resulting_pid.append(msg->payload());
            }
        });

        EXPECT_EQ(resulting_pid, expected_pid.value_or(pid));

        if (formats.size() == 1)
        {
            EXPECT_EQ(packet_format::complete, formats.front());
        }
        else
        {
            EXPECT_EQ(packet_format::start, formats.front());
            EXPECT_EQ(packet_format::end, formats.back());
            for (size_t i = 1; i + 1 < formats.size(); ++i)
                EXPECT_EQ(packet_format::cont, formats[i]);
        }

        return formats.size();
    };

    EXPECT_EQ(1u, run_test("ABCDE"));
    EXPECT_EQ(1u, run_test("14AD4C5HE5EA9F"));
    EXPECT_EQ(2u, run_test("14AD4C5HE5EA9F1"));
    EXPECT_EQ(2u, run_test("14AD4C5HE5EA9F14AD4C5HE5EA9F"));
    EXPECT_EQ(3u, run_test("14AD4C5HE5EA9F14AD4C5HE5EA9F14AD4C"));
    EXPECT_EQ(3u, run_test("14AD4C5HE5EA9F14AD4C5HE5EA9F14AD4C5HE5EA9F"));

#ifndef NDEBUG
    // exceeding the new 42 character limit must trip the assert in debug builds
    EXPECT_DEATH(run_test("14AD4C5HE5EA9F14AD4C5HE5EA9F14AD4C5HE5EA9FX"), "");
#else
    // in release builds assertions are compiled out: the id must be silently
    // truncated to 42 characters instead of being sent in full
    EXPECT_EQ(3u,
              run_test("14AD4C5HE5EA9F14AD4C5HE5EA9F14AD4C5HE5EA9FX", "14AD4C5HE5EA9F14AD4C5HE5EA9F14AD4C5HE5EA9F"));
#endif
}

//-----------------------------------------------

TEST_F(stream_message, stream_configuration_request)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_stream_configuration_request(protocol::midi2);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0050200u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(stream_status::stream_configuration_request, m.status());

        EXPECT_TRUE(as_stream_configuration_view(m));

        auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi2, v.protocol());
        EXPECT_EQ(0u, v.extensions());
    }

    {
        const midi::stream_message m =
          make_stream_configuration_request(protocol::midi1, extensions::jitter_reduction_receive);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0050102u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(stream_status::stream_configuration_request, m.status());

        EXPECT_TRUE(as_stream_configuration_view(m));

        auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi1, v.protocol());
        EXPECT_EQ(extensions::jitter_reduction_receive, v.extensions());
    }

    {
        constexpr midi::stream_message m = make_stream_configuration_request(
          protocol::midi2, extensions::jitter_reduction_transmit + extensions::jitter_reduction_receive);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0050203u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(stream_status::stream_configuration_request, m.status());

        EXPECT_TRUE(as_stream_configuration_view(m));

        auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi2, v.protocol());
        EXPECT_EQ(extensions::jitter_reduction_transmit + extensions::jitter_reduction_receive, v.extensions());
    }

    {
        EXPECT_FALSE(as_endpoint_info_view(make_endpoint_name_message(packet_format::cont, "vice name in t")));
    }
}

//-----------------------------------------------

TEST_F(stream_message, stream_configuration_request_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m =
          make_stream_configuration_request(protocol::midi1, extensions::jitter_reduction_receive);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_stream_configuration_view(m));

        constexpr auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi1, v.protocol());
        EXPECT_EQ(extensions::jitter_reduction_receive, v.extensions());
    }

    {
        static const midi::stream_message m =
          make_stream_configuration_request(protocol::midi2, extensions::jitter_reduction_transmit);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_stream_configuration_view(m));

        const auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi2, v.protocol());
        EXPECT_EQ(extensions::jitter_reduction_transmit, v.extensions());
    }

    {
        EXPECT_FALSE(as_stream_configuration_view(make_endpoint_name_message(packet_format::cont, "vice name in t")));
    }
}

//-----------------------------------------------

TEST_F(stream_message, make_stream_configuration_notification)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_stream_configuration_notification(protocol::midi1);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0060100u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(stream_status::stream_configuration_notify, m.status());

        EXPECT_TRUE(as_stream_configuration_view(m));

        auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi1, v.protocol());
        EXPECT_EQ(0u, v.extensions());
    }

    {
        const midi::stream_message m =
          make_stream_configuration_notification(protocol::midi2, extensions::jitter_reduction_transmit);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0060201u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(stream_status::stream_configuration_notify, m.status());

        EXPECT_TRUE(as_stream_configuration_view(m));

        auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi2, v.protocol());
        EXPECT_EQ(extensions::jitter_reduction_transmit, v.extensions());
    }
}

//-----------------------------------------------

TEST_F(stream_message, make_stream_configuration_notification_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m =
          make_stream_configuration_notification(protocol::midi2, extensions::jitter_reduction_transmit);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_stream_configuration_view(m));

        constexpr auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi2, v.protocol());
        EXPECT_EQ(extensions::jitter_reduction_transmit, v.extensions());
    }

    {
        static const midi::stream_message m = make_stream_configuration_notification(protocol::midi1);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_stream_configuration_view(m));

        const auto v = stream_configuration_view{ m };
        EXPECT_EQ(protocol::midi1, v.protocol());
        EXPECT_EQ(0u, v.extensions());
    }

    {
        EXPECT_FALSE(as_stream_configuration_view(universal_packet(0x41000000)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, function_block_discovery)
{
    using namespace midi;

    {
        constexpr midi::stream_message m =
          make_function_block_discovery_message(0xFF, discovery_filter::function_block_all);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF010FF03u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_discovery, m.status());

        EXPECT_TRUE(as_function_block_discovery_view(m));

        auto v = function_block_discovery_view{ m };
        EXPECT_EQ(0xFFu, v.function_block());
        EXPECT_EQ(discovery_filter::function_block_all, v.filter());
    }

    {
        const midi::stream_message m = make_function_block_discovery_message(5, discovery_filter::function_block_name);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0100502u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_discovery, m.status());

        EXPECT_TRUE(as_function_block_discovery_view(m));

        auto v = function_block_discovery_view{ m };
        EXPECT_EQ(5, v.function_block());
        EXPECT_EQ(discovery_filter::function_block_name, v.filter());
    }
}

//-----------------------------------------------

TEST_F(stream_message, function_block_discovery_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m =
          make_function_block_discovery_message(5, discovery_filter::function_block_name);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_function_block_discovery_view(m));

        constexpr auto v = function_block_discovery_view{ m };
        EXPECT_EQ(5, v.function_block());
        EXPECT_EQ(discovery_filter::function_block_name, v.filter());

        EXPECT_FALSE(v.requests_function_block(0));
        EXPECT_TRUE(v.requests_function_block(5));
        EXPECT_TRUE(v.requests_name());
        EXPECT_FALSE(v.requests_info());
    }

    {
        static const midi::stream_message m =
          make_function_block_discovery_message(0xE, discovery_filter::function_block_info);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_function_block_discovery_view(m));

        const auto v = function_block_discovery_view{ m };
        EXPECT_EQ(0xE, v.function_block());
        EXPECT_EQ(discovery_filter::function_block_info, v.filter());

        EXPECT_FALSE(v.requests_function_block(0));
        EXPECT_FALSE(v.requests_function_block(5));
        EXPECT_TRUE(v.requests_function_block(0xE));
        EXPECT_FALSE(v.requests_name());
        EXPECT_TRUE(v.requests_info());
    }

    {
        constexpr midi::stream_message m =
          make_function_block_discovery_message(0xFF, discovery_filter::function_block_all);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF010FF03u, m.data[0]);
        EXPECT_EQ(0u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_discovery, m.status());

        EXPECT_TRUE(as_function_block_discovery_view(m));

        auto v = function_block_discovery_view{ m };
        EXPECT_EQ(0xFFu, v.function_block());
        EXPECT_EQ(discovery_filter::function_block_all, v.filter());

        for (uint8_t block = 0; block < 32; ++block)
        {
            EXPECT_TRUE(v.requests_function_block(block));
        }
        EXPECT_TRUE(v.requests_name());
        EXPECT_TRUE(v.requests_info());
    }

    {
        EXPECT_FALSE(as_function_block_discovery_view(make_stream_configuration_request(protocol::midi2)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, function_block_info)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_function_block_info_message(1, 3, 4, 5);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0118133u, m.data[0]);
        EXPECT_EQ(0x04050000u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_info, m.status());

        EXPECT_TRUE(as_function_block_info_view(m));

        auto v = function_block_info_view{ m };
        EXPECT_TRUE(v.active());
        EXPECT_EQ(1u, v.function_block());
        EXPECT_EQ(0b11, v.direction());
        EXPECT_EQ(0u, v.midi1());
        EXPECT_EQ(0b11, v.ui_hint());
        EXPECT_EQ(4u, v.first_group());
        EXPECT_EQ(5u, v.num_groups_spanned());
        EXPECT_EQ(0u, v.ci_message_version());
        EXPECT_EQ(0u, v.max_num_sysex8_streams());
    }

    {
        const midi::stream_message m = make_function_block_info_message(8, 1, 6, 4);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0118811u, m.data[0]);
        EXPECT_EQ(0x06040000u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_info, m.status());

        EXPECT_TRUE(as_function_block_info_view(m));

        auto v = function_block_info_view{ m };
        EXPECT_TRUE(v.active());
        EXPECT_EQ(8u, v.function_block());
        EXPECT_EQ(0b01, v.direction());
        EXPECT_EQ(0u, v.midi1());
        EXPECT_EQ(0b01, v.ui_hint());
        EXPECT_EQ(6u, v.first_group());
        EXPECT_EQ(4u, v.num_groups_spanned());
        EXPECT_EQ(0u, v.ci_message_version());
        EXPECT_EQ(0u, v.max_num_sysex8_streams());
    }

    {
        constexpr function_block_options options = {
            true,                                     // active
            function_block_options::direction_input,  // direction
            function_block_options::midi1_31250,      // midi1
            function_block_options::ui_hint_receiver, // ui_hint
            0x02,                                     // ci_message_version
            4                                         // max_num_sysex8_streams
        };
        constexpr midi::stream_message m = make_function_block_info_message(4, options, 3, 1);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0118419u, m.data[0]);
        EXPECT_EQ(0x03010204u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_info, m.status());

        EXPECT_TRUE(as_function_block_info_view(m));

        auto v = function_block_info_view{ m };
        EXPECT_TRUE(v.active());
        EXPECT_EQ(4u, v.function_block());
        EXPECT_EQ(0b01, v.direction());
        EXPECT_EQ(2u, v.midi1());
        EXPECT_EQ(3u, v.first_group());
        EXPECT_EQ(1u, v.num_groups_spanned());
        EXPECT_EQ(0x02u, v.ci_message_version());
        EXPECT_EQ(4u, v.max_num_sysex8_streams());
    }

    {
        constexpr function_block_options options = {
            false,                                        // active
            function_block_options::direction_output,     // direction
            function_block_options::midi1_unrestricted,   // midi1
            function_block_options::ui_hint_as_direction, // ui_hint
            0x01,                                         // ci_message_version
            2                                             // max_num_sysex8_streams
        };
        const midi::stream_message m = make_function_block_info_message(7, options, 8, 3);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0110726u, m.data[0]);
        EXPECT_EQ(0x08030102u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_info, m.status());

        EXPECT_TRUE(as_function_block_info_view(m));

        auto v = function_block_info_view{ m };
        EXPECT_FALSE(v.active());
        EXPECT_EQ(7u, v.function_block());
        EXPECT_EQ(0b10, v.direction());
        EXPECT_EQ(1u, v.midi1());
        EXPECT_EQ(8u, v.first_group());
        EXPECT_EQ(3u, v.num_groups_spanned());
        EXPECT_EQ(0x01u, v.ci_message_version());
        EXPECT_EQ(2u, v.max_num_sysex8_streams());
    }

    {
        constexpr function_block_options options = {
            true,                                   // active
            function_block_options::bidirectional,  // direction
            function_block_options::not_midi1,      // midi1
            function_block_options::ui_hint_sender, // ui_hint
            0x03,                                   // ci_message_version
            0                                       // max_num_sysex8_streams
        };
        constexpr midi::stream_message m = make_function_block_info_message(31, options, 0xE, 2);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0119F23u, m.data[0]);
        EXPECT_EQ(0x0E020300u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_info, m.status());

        EXPECT_TRUE(as_function_block_info_view(m));

        auto v = function_block_info_view{ m };
        EXPECT_TRUE(v.active());
        EXPECT_EQ(31u, v.function_block());
        EXPECT_EQ(0b11, v.direction());
        EXPECT_EQ(0u, v.midi1());
        EXPECT_EQ(0xEu, v.first_group());
        EXPECT_EQ(2u, v.num_groups_spanned());
        EXPECT_EQ(0x03u, v.ci_message_version());
        EXPECT_EQ(0u, v.max_num_sysex8_streams());
    }

    // a function block spanning all 16 groups
    {
        const midi::stream_message m = make_function_block_info_message(0, 3, 0, 16);

        EXPECT_EQ(0xF0118033u, m.data[0]);
        EXPECT_EQ(0x00100000u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        auto v = as_function_block_info_view(m);
        ASSERT_TRUE(v);
        EXPECT_EQ(0u, v->first_group());
        EXPECT_EQ(16u, v->num_groups_spanned());
    }

    {
        constexpr function_block_options options = {
            true,                                     // active
            function_block_options::direction_input,  // direction
            function_block_options::midi1_31250,      // midi1
            function_block_options::ui_hint_receiver, // ui_hint
            0x02,                                     // ci_message_version
            4                                         // max_num_sysex8_streams
        };
        constexpr midi::stream_message m = make_function_block_info_message(0, options, 0, 16);

        static_assert(m.get_byte(5) == 16);

        EXPECT_EQ(0xF0118019u, m.data[0]);
        EXPECT_EQ(0x00100204u, m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        auto v = as_function_block_info_view(m);
        ASSERT_TRUE(v);
        EXPECT_EQ(0u, v->first_group());
        EXPECT_EQ(16u, v->num_groups_spanned());
    }
}

//-----------------------------------------------

TEST_F(stream_message, function_block_info_view)
{
    using namespace midi;

    {
        static constexpr function_block_options options = {
            false,                                        // active
            function_block_options::direction_output,     // direction
            function_block_options::midi1_unrestricted,   // midi1
            function_block_options::ui_hint_as_direction, // ui_hint
            0x01,                                         // ci_message_version
            2                                             // max_num_sysex8_streams
        };
        static constexpr midi::stream_message m = make_function_block_info_message(7, options, 8, 3);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_function_block_info_view(m));

        constexpr auto v = function_block_info_view{ m };
        EXPECT_FALSE(v.active());
        EXPECT_EQ(7u, v.function_block());
        EXPECT_EQ(0b10, v.direction());
        EXPECT_EQ(1u, v.midi1());
        EXPECT_EQ(8u, v.first_group());
        EXPECT_EQ(3u, v.num_groups_spanned());
        EXPECT_EQ(0x01u, v.ci_message_version());
        EXPECT_EQ(2u, v.max_num_sysex8_streams());
    }

    {
        static constexpr function_block_options options = {
            true,                                         // active
            function_block_options::direction_input,      // direction
            function_block_options::midi1_31250,          // midi1
            function_block_options::ui_hint_as_direction, // ui_hint
            0x02,                                         // ci_message_version
            4                                             // max_num_sysex8_streams
        };
        static const midi::stream_message m = make_function_block_info_message(4, options, 0xE, 2);

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_function_block_info_view(m));

        const auto v = function_block_info_view{ m };
        EXPECT_TRUE(v.active());
        EXPECT_EQ(4u, v.function_block());
        EXPECT_EQ(0b01, v.direction());
        EXPECT_EQ(2u, v.midi1());
        EXPECT_EQ(0xEu, v.first_group());
        EXPECT_EQ(2u, v.num_groups_spanned());
        EXPECT_EQ(0x02u, v.ci_message_version());
        EXPECT_EQ(4u, v.max_num_sysex8_streams());
    }

    {
        EXPECT_FALSE(as_function_block_info_view(make_stream_configuration_request(protocol::midi2)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, function_block_name)
{
    using namespace midi;

    {
        constexpr midi::stream_message m = make_function_block_name_message(packet_format::complete, 5, "Main");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF0120500u + 'M', m.data[0]);
        EXPECT_EQ(0u + ('a' << 24) + ('i' << 16) + ('n' << 8), m.data[1]);
        EXPECT_EQ(0u, m.data[2]);
        EXPECT_EQ(0u, m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::complete, m.format());
        EXPECT_EQ(stream_status::function_block_name, m.status());

        EXPECT_TRUE(as_function_block_name_view(m));

        auto v = function_block_name_view{ m };
        EXPECT_EQ(v.payload(), "Main");
    }

    {
        const midi::stream_message m = make_function_block_name_message(packet_format::start, 0xA, "Start of Name");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_EQ(0xF4120A00u + 'S', m.data[0]);
        EXPECT_EQ(0u + ('t' << 24) + ('a' << 16) + ('r' << 8) + 't', m.data[1]);
        EXPECT_EQ(0u + (' ' << 24) + ('o' << 16) + ('f' << 8) + ' ', m.data[2]);
        EXPECT_EQ(0u + ('N' << 24) + ('a' << 16) + ('m' << 8) + 'e', m.data[3]);

        EXPECT_EQ(4u, m.size());
        EXPECT_EQ(packet_type::stream, m.type());
        EXPECT_EQ(packet_format::start, m.format());
        EXPECT_EQ(stream_status::function_block_name, m.status());

        EXPECT_TRUE(as_function_block_name_view(m));

        auto v = function_block_name_view{ m };
        EXPECT_EQ(v.payload(), "Start of Name");
    }
}

//-----------------------------------------------

TEST_F(stream_message, function_block_name_view)
{
    using namespace midi;

    {
        static constexpr midi::stream_message m = make_function_block_name_message(packet_format::complete, 5, "Main");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_function_block_name_view(m));

        constexpr auto v = function_block_name_view{ m };
        EXPECT_EQ(packet_format::complete, v.format());
        EXPECT_EQ(5u, v.function_block());
        EXPECT_EQ(v.payload(), "Main");
    }

    {
        const midi::stream_message m = make_function_block_name_message(packet_format::start, 0xA, "Start of Name");

        EXPECT_TRUE(is_stream_message(m));

        EXPECT_TRUE(as_function_block_name_view(m));

        const auto v = function_block_name_view{ m };
        EXPECT_EQ(packet_format::start, v.format());
        EXPECT_EQ(0xAu, v.function_block());
        EXPECT_EQ(v.payload(), "Start of Name");
    }

    {
        EXPECT_FALSE(as_function_block_name_view(make_function_block_discovery_message(0xE, 4)));
    }
}

//-----------------------------------------------

TEST_F(stream_message, send_function_block_name)
{
    using namespace midi;

    auto run_test = [](uint7_t block, std::string_view name) {
        size_t      number_of_packets = 0;
        std::string resulting_name;
        send_function_block_name(block, name, [&](const midi::universal_packet& p) {
            auto msg = as_function_block_name_view(p);
            EXPECT_TRUE(msg);
            if (msg)
            {
                EXPECT_EQ(msg->function_block(), block);

                ++number_of_packets;
                resulting_name.append(msg->payload());
            }
        });

        EXPECT_EQ(resulting_name, name);
        return number_of_packets;
    };

    EXPECT_EQ(1u, run_test(0, "short name"));
    EXPECT_EQ(1u, run_test(4, "short name ?!"));
    EXPECT_EQ(2u, run_test(7, "short name ?!?"));
    EXPECT_EQ(2u, run_test(31, "A reasonably long name"));
    EXPECT_EQ(3u, run_test(9, "A pretty long name that needs 3 packets"));
    EXPECT_EQ(4u, run_test(14, "An even longer name that needs four packets"));
}
