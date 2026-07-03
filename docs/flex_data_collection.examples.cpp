#include <midi/flex_data_collection.h>
#include <midi/flex_data_collector.h>

#include <string_view>

void flex_data_collection_examples()
{
    using namespace midi;

    // a project name message (metadata text) spanning multiple packets
    const std::string_view     text = "A project name longer than twelve characters";
    const flex_data_collection name{
        packet_address::group, 0, 0x01, 0x01, flex_data_collection::data_type(text.begin(), text.end())
    };

    for (const auto& p : as_flex_data_packets(name))
    {
        // send packet
        // ...
        (void)p;
    }

    // or send packets without allocating a vector
    send_flex_data_collection(name, 0, [](const flex_data_message& p) {
        // send packet
        // ...
        (void)p;
    });
}

void flex_data_collector_examples()
{
    using namespace midi;

    universal_packet p;

    flex_data_collector c{ [](const flex_data_collection& d) {
        if (d.statusBank == 0x01)
        {
            // metadata text, interpret d.payload depending on d.status
            // ...
        }
    } };

    if (is_flex_data_message(p))
        c.feed(p);
}

void run_flex_data_collection_examples()
{
    flex_data_collection_examples();
    flex_data_collector_examples();
}
