# Flex Data Collection

Code examples can be found in [`flex_data_collection.examples.cpp`](flex_data_collection.examples.cpp),
declarations in [`flex_data_collection.h`](../inc/midi/flex_data_collection.h) and
[`flex_data_collector.h`](../inc/midi/flex_data_collector.h).

While [`flex_data_message`](flex_data_message.md) represents a single _Flex Data_ packet,
`flex_data_collection` represents a complete message that may span multiple packets
(`start`, `cont`, `end`). `payload` holds the payload bytes of all packets in order, 12
bytes per packet. `statusBank` and `status` define the meaning of `payload`. The UMP
specification limits a message to 32 packets, so `max_payload_size` is 384 bytes.

## Sending Flex Data

`send_flex_data_collection` splits a message into one `complete` packet, or into a `start` /
`cont` / `end` sequence, and calls the sender with each packet without allocating.
`as_flex_data_packets` returns the packets in a vector instead. The payload must not exceed
`max_payload_size`.

## Collecting Flex Data

Feed incoming packets into `flex_data_collector::feed()`. When a `complete` packet or the
`end` packet of a sequence arrives, `feed()` calls the callback with the reassembled
`flex_data_collection`. `feed()` does not check the group of a packet, so use one collector
per group. It ignores packets that are not _Flex Data_, so _System Real Time_ and _JR Clock_
messages may occur between the packets of a message. `feed()` discards an incomplete message
on an out-of-sequence packet, on a `cont` or `end` packet whose address, channel, status
bank or status differs from the `start` packet, and on a payload exceeding
`max_payload_size` or the lower limit set with `set_max_payload_size()`. That limit is
rounded up to a multiple of 12 bytes and is at least 12 bytes, so a limit of 100 accepts
9 packets (108 bytes) and a limit below 12 still accepts a single `complete` packet.
`set_max_payload_size()` also reserves the payload capacity for that limit, so collecting
a message does not reallocate.

The collected `payload` is always a multiple of 12 bytes. A _Flex Data_ message does not
carry its length, so `payload` includes the unused bytes of the final packet.
