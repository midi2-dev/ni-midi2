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

#include <midi/flex_data_collection.h>
#include <midi/universal_packet.h>

#include <functional>
#include <utility>

//--------------------------------------------------------------------------

namespace midi {

//--------------------------------------------------------------------------
//! Reassembles Flex Data messages from the packets of a single group
class flex_data_collector
{
  public:
    using callback = std::function<void(const flex_data_collection&)>;

    explicit flex_data_collector(callback);

    void set_callback(callback);

    //! limit maximum size of accepted payload (default flex_data_collection::max_payload_size),
    //! rounded up to a multiple of 12 bytes (whole packets), at least 12 bytes (one packet)
    //! and at most the default, and reserve that capacity for the payload
    void set_max_payload_size(size_t);

    void feed(const universal_packet&);
    void reset();

  private:
    flex_data_collection m_flex_data;
    size_t               m_max_payload_size{ flex_data_collection::max_payload_size };
    packet_format        m_state{ packet_format::start };
    callback             m_cb;
};

//--------------------------------------------------------------------------

inline flex_data_collector::flex_data_collector(callback cb)
  : m_cb(std::move(cb))
{
}
inline void flex_data_collector::set_callback(callback cb)
{
    m_cb = std::move(cb);
}

//--------------------------------------------------------------------------

} // namespace midi

//--------------------------------------------------------------------------
