# v1.16.0

* add `flex_data_collection` with `send_flex_data_collection` / `as_flex_data_packets` for _Flex Data_ messages spanning multiple packets
* add `flex_data_collector`, which reassembles _Flex Data_ messages from incoming packets

# v1.15.0

* add `universal_packet::has_group()` to detect groupless messages (Utility, UMP Stream)
* fix `make_function_block_info_message()` encoding 16 Groups Spanned as 0: `num_groups_spanned` is now `uint8_t` and asserted to be in 1..16, with `first_group + num_groups_spanned` <= 16

# v1.14.0

* add `same_profile()`, which compares a Standard Defined Profile ID by bytes 1 to 3
* make the `profile_id` equality operator `constexpr`

# v1.13.2

* `profile_details_inquiry_view` and `profile_details_reply_view` derive from `profile_id_view`, and `profile_id_view` validates the _Profile Details_ and _Profile Specific Data_ messages too, so code can read the profile ID and the destination MUID of any of them through the common base

# v1.13.1

* add Mixed Data Set sources to `NI.package.cmake`

# v1.13.0

* add `get_channel_coarse_tuning_value()` / `get_channel_fine_tuning_value()`
* add `make_channel_coarse_tuning_message()` / `make_channel_fine_tuning_message()` / `make_channel_tuning_messages()`
* fix maximum _Product Instance ID_ length from 16 to 42 bytes
* introduce `cmake` option `NIMIDI2_DISCOVER_TESTS` to discover individual tests (`gtest_discover_tests`)

# v1.12.1

* add equality operators to `device_identity`

# v1.12.0

* add _Mixed Data Set_ support: `mixed_data_set_header_packet` / `mixed_data_set_payload_packet` incl. views and factory functions
* add `mixed_data_set` with `send_mixed_data_set` / `as_mixed_data_set_packets`
* add `mixed_data_set_collector` reassembling _Mixed Data Sets_ from incoming packets (16 simultaneous `mds_id`s)
* make `profile_id` constructors `constexpr`

# v1.11.0

* add data_byte accessors to `flex_data_message_view`
* improve documentation for `flex data` and `stream` messages
* add examples for `flex data` and `stream` messages

# v1.10.1

* fix AKAIs manufacturer ID

# v1.10.0

* improve documentation and add example code (part 1, more to follow)
* add convenience functions to add `uint32` (5 bytes) to `sysex7`

# v1.9.0

* remove redundant _midi2_ from APIs and deprecate old versions
* add `is_registered_per_note_controller_pitch_message()`
* add convinience conversions between `controller_value` and `pitch_7_25`

# v1.8.5

* support 14 bit in `controller_value`, useful for MIDI 1 (N)RPNs

# v1.8.4

* fix Property Exchange chunk validation

# v1.8.3

* more VS 2022 warning fixes

# v1.8.2

* fix VS 2022 warnings in as_double() tests

# v1.8.1

* fix signed/unsigned mismatch warning with older MSVC compilers

# v1.8.0

* fix MIDI CI profile messages, some implementations were not yet compatible with MIDI CI 1.2

# v1.7.0

* add note attribute helpers
* add pitch bend sensitivity helpers

# v1.6.0

* add support for double precision numbers
* fix under/overflows in +operators

# v1.5.1

* fix channel parameters to `channel_t` type alias

# v1.5.0

* sysex: support for polymorphic memory resources
* minor unit test tweaks
* CI: verify non-unity builds and pmr sysex option

# v1.4.0

* fix: add missing `target_muid` to `make_invalidate_muid_message` and `invalidate_muid_view`

# v1.3.0

* add 'is_midi2_<xxx>_message' for per note and registered / assignable controller messages
* add CI badges to README
* `pre-commit` updates
* sysex collectors: `clear()` sysex in `reset()`

# v1.2.0

* add support for System Exclusive 8 messages
* introduce `sysex7_packet`, move payload members from `data_message` into `sysex7_packet`

## Migration guide

`make_sysex7_<XXX>_packet` factory functions now return `sysex7_packet` instead of `data_packet`.
This might require minor changes to variable types and function signatures.

# v1.1.1

* fix `device_identity` handling in MIDI CI and stream messages
* fix faulty assertions in `sysex7::add_uint14` / `sysex7::add_uint28`

# v1.1.0

* cherry-pick UMP specification `scaleUp` as `upsample_x_to_ybit`
* add `as_midi1_channel_voice_message` and `as_midi1_channel_voice_message`
* add `send_sysex7` and `send_xxx` stream messages
* introduce `sysex::data_type` and optional custom sysex data allocator
* improve MIDI-CI message creation to avoid redundant resizes/allocs of sysex data vector
* introduce sysex7_collector::set_max_sysex_data_size
* some more minor tweaks and improvements

# v1.0.0

* initial public release
