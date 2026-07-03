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

#include <midi/flex_data_collection.h>

#include <string>
#include <string_view>

//-----------------------------------------------

namespace flex_data_test_data {

inline midi::flex_data_collection::data_type payload_of(std::string_view text)
{
    return midi::flex_data_collection::data_type(text.begin(), text.end());
}

//! payload text up to the first zero (padding) byte
inline std::string text_of(const midi::flex_data_collection& d)
{
    std::string result;
    for (auto b : d.payload)
    {
        if (!b)
            break;
        result.push_back(char(b));
    }
    return result;
}

} // namespace flex_data_test_data

//-----------------------------------------------
