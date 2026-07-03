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

#pragma once

//--------------------------------------------------------------------------

#include <midi/flex_data_message.h>
#include <midi/sysex.h>
#include <midi/types.h>
#include <midi/universal_packet.h>

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <initializer_list>
#include <utility>
#include <vector>

//--------------------------------------------------------------------------

namespace midi {

//--------------------------------------------------------------------------
//! A Flex Data message spanning one or more packets
struct flex_data_collection
{
    using data_type = sysex::data_type; //!< same data type (and allocator configuration) as sysex

    static constexpr size_t payload_bytes_per_packet = 12; //!< payload bytes of a single Flex Data packet
    static constexpr size_t max_payload_size         = 32 * payload_bytes_per_packet; //!< Spec limits to max 32 packets

    packet_address address{ packet_address::channel }; //!< packet address
    channel_t      channel{ 0 };                       //!< channel, must be 0 unless address is packet_address::channel
    status_t       statusBank{ 0 };                    //!< status bank
    status_t       status{ 0 };                        //!< status within status bank
    data_type      payload; //!< payload bytes (includes the unused bytes of the final packet)

    flex_data_collection() = default;

    /*! \param address_ packet address
        \param channel_ channel, must be 0 unless address is packet_address::channel
        \param status_bank status bank
        \param status_ status within status bank
    */
    flex_data_collection(packet_address   address_,
                         channel_t        channel_,
                         status_t         status_bank,
                         status_t status_ NIMIDI2_PMR_SYSEX_DATA_ARG)
      : address(address_)
      , channel(channel_)
      , statusBank(status_bank)
      , status(status_)
      , payload(NIMIDI2_PMR_SYSEX_DATA_DATA_INITIALIZER)
    {
        assert(channel <= 15u);
        assert((address == packet_address::channel) || (channel == 0));
    }

    /*! \param address_ packet address
        \param channel_ channel, must be 0 unless address is packet_address::channel
        \param status_bank status bank
        \param status_ status within status bank
        \param d payload bytes
    */
    flex_data_collection(packet_address address_,
                         channel_t      channel_,
                         status_t       status_bank,
                         status_t       status_,
                         data_type d    NIMIDI2_PMR_SYSEX_DATA_ARG)
      : address(address_)
      , channel(channel_)
      , statusBank(status_bank)
      , status(status_)
      , payload(std::move(d) NIMIDI2_PMR_SYSEX_DATA_DATA_INITIALIZER_SUFFIX)
    {
        assert(channel <= 15u);
        assert((address == packet_address::channel) || (channel == 0));
    }

    /*! \param address_ packet address
        \param channel_ channel, must be 0 unless address is packet_address::channel
        \param status_bank status bank
        \param status_ status within status bank
        \param d payload bytes
    */
    flex_data_collection(packet_address                   address_,
                         channel_t                        channel_,
                         status_t                         status_bank,
                         status_t                         status_,
                         std::initializer_list<uint8_t> d NIMIDI2_PMR_SYSEX_DATA_ARG)
      : address(address_)
      , channel(channel_)
      , statusBank(status_bank)
      , status(status_)
      , payload(d.begin(), d.end() NIMIDI2_PMR_SYSEX_DATA_DATA_INITIALIZER_SUFFIX)
    {
        assert(channel <= 15u);
        assert((address == packet_address::channel) || (channel == 0));
    }

    flex_data_collection(const flex_data_collection&) = default;
    flex_data_collection(flex_data_collection&&)      = default;

    ~flex_data_collection() = default;

    flex_data_collection& operator=(const flex_data_collection&) = default;
    flex_data_collection& operator=(flex_data_collection&&)      = default;

    bool operator==(const flex_data_collection&) const;
    bool operator!=(const flex_data_collection&) const;

    void clear();
};

//--------------------------------------------------------------------------

//! payload size must not exceed flex_data_collection::max_payload_size
template<typename Sender>
void send_flex_data_collection(const flex_data_collection&, group_t, Sender&&);

std::vector<flex_data_message> as_flex_data_packets(const flex_data_collection&, group_t = 0);

//----------------------------------------------- inline implementations

inline bool flex_data_collection::operator==(const flex_data_collection& other) const
{
    return (address == other.address) && (channel == other.channel) && (statusBank == other.statusBank) &&
           (status == other.status) && (payload == other.payload);
}

inline bool flex_data_collection::operator!=(const flex_data_collection& other) const
{
    return !operator==(other);
}

inline void flex_data_collection::clear()
{
    address    = packet_address::channel;
    channel    = 0;
    statusBank = 0;
    status     = 0;
    payload.clear();
}

//--------------------------------------------------------------------------

template<typename Sender>
void send_flex_data_collection(const flex_data_collection& fd, group_t group, Sender&& sender)
{
    constexpr size_t payload_bytes_per_packet = flex_data_collection::payload_bytes_per_packet;

    const size_t payload_size = fd.payload.size();
    assert(payload_size <= flex_data_collection::max_payload_size);

    if (payload_size <= payload_bytes_per_packet)
    {
        auto p =
          make_flex_data_message(group, packet_format::complete, fd.address, fd.channel, fd.statusBank, fd.status);
        for (size_t b = 0; b < payload_size; ++b)
        {
            p.set_byte(4 + b, fd.payload[b]);
        }
        sender(p);
        return;
    }

    size_t offset = 0;
    while (offset < payload_size)
    {
        const size_t remaining = payload_size - offset;
        const auto   format    = (offset == 0)                             ? packet_format::start
                                 : (remaining <= payload_bytes_per_packet) ? packet_format::end
                                                                           : packet_format::cont;
        const size_t numBytes  = std::min(remaining, payload_bytes_per_packet);

        auto p = make_flex_data_message(group, format, fd.address, fd.channel, fd.statusBank, fd.status);
        for (size_t b = 0; b < numBytes; ++b)
        {
            p.set_byte(4 + b, fd.payload[offset + b]);
        }
        sender(p);

        offset += numBytes;
    }
}

//--------------------------------------------------------------------------

inline std::vector<flex_data_message> as_flex_data_packets(const flex_data_collection& fd, group_t group)
{
    std::vector<flex_data_message> result;
    result.reserve(fd.payload.size() / flex_data_collection::payload_bytes_per_packet + 1);

    send_flex_data_collection(fd, group, [&](const flex_data_message& p) { result.push_back(p); });

    return result;
}

//--------------------------------------------------------------------------

} // namespace midi

//--------------------------------------------------------------------------
