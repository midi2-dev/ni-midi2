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

#include <midi/flex_data_collector.h>

#include <algorithm>

//--------------------------------------------------------------------------

namespace midi {

//--------------------------------------------------------------------------

void flex_data_collector::set_max_payload_size(size_t s)
{
    constexpr size_t payload_bytes_per_packet = flex_data_collection::payload_bytes_per_packet;
    // at least one packet, at most max_payload_size
    const size_t limit = std::clamp(s, payload_bytes_per_packet, flex_data_collection::max_payload_size);
    // round up to nearest multiple of 12
    m_max_payload_size = (limit + payload_bytes_per_packet - 1) / payload_bytes_per_packet * payload_bytes_per_packet;
    m_flex_data.payload.reserve(m_max_payload_size);
}

//--------------------------------------------------------------------------

void flex_data_collector::feed(const universal_packet& p)
{
    if (!is_flex_data_message(p))
        return;

    constexpr size_t payload_bytes_per_packet = flex_data_collection::payload_bytes_per_packet;

    const auto m = flex_data_message_view{ p };

    // the channel field is reserved unless the message is sent to a channel
    const channel_t channel = (m.address() == packet_address::channel) ? m.channel() : 0;

    switch (m.format())
    {
    case packet_format::complete:
    case packet_format::start:
        if (m_state != packet_format::start)
        {
            // invalid message sequence, discard the incomplete message
            reset();
        }
        m_flex_data.address    = m.address();
        m_flex_data.channel    = channel;
        m_flex_data.statusBank = m.status_bank();
        m_flex_data.status     = m.status();
        break;
    default:
        if (m_state != packet_format::cont)
        {
            // invalid message sequence, reset
            reset();
            return;
        }
        if ((m.address() != m_flex_data.address) || (channel != m_flex_data.channel) ||
            (m.status_bank() != m_flex_data.statusBank) || (m.status() != m_flex_data.status))
        {
            // address, channel, status bank or status differs from start packet, reset
            reset();
            return;
        }
    }

    if (m_flex_data.payload.size() + payload_bytes_per_packet > m_max_payload_size)
    {
        // payload size exceeds limit, wait for start of new flex data message
        reset();
        return;
    }

    for (size_t b = 0; b < payload_bytes_per_packet; ++b)
    {
        m_flex_data.payload.push_back(p.get_byte(4 + b));
    }

    switch (m.format())
    {
    case packet_format::complete:
    case packet_format::end:
        if (m_cb)
        {
            m_cb(m_flex_data);
        }
        reset();
        break;
    default:
        m_state = packet_format::cont;
        break;
    }
}

//--------------------------------------------------------------------------

void flex_data_collector::reset()
{
    m_flex_data.clear();
    m_state = packet_format::start;
}

//--------------------------------------------------------------------------

} // namespace midi

//--------------------------------------------------------------------------
