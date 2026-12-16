#include "packet_cache.h"

PacketCache::PacketCache()
    : _head(0), _count(0) {}

bool PacketCache::contains(const Packet& packet) const {
    if (packet.bad_packet) {
        return false;
    }

    for (size_t i = 0; i < _count; i++) {
        size_t idx = (_head + PACKET_CACHE_SIZE - 1 - i) % PACKET_CACHE_SIZE; // parcours à rebours
        const PacketCacheEntry& entry = _entries[idx];

        if (entry.has_destination == packet._has_destination){
            if (entry.source_address == packet._source_adress &&
                entry.destination_address == packet._destination_adress &&
                entry.packet_number == packet._packet_number) {
            return true;
            }
        } else {
            if (entry.source_address == packet._source_adress &&
                entry.packet_number == packet._packet_number) {
            return true;
            }
        }
    }

    return false;
}

void PacketCache::add(const Packet& packet) {
    if (packet.bad_packet) {
        return;
    }

    if (_entries[_head].has_destination == packet._has_destination) {
        _entries[_head].source_address = packet._source_adress;
        _entries[_head].destination_address = packet._destination_adress;
        _entries[_head].packet_number  = packet._packet_number;
    } else {
        _entries[_head].source_address = packet._source_adress;
        _entries[_head].packet_number  = packet._packet_number;
    }

    _head = (_head + 1) % PACKET_CACHE_SIZE;
    if (_count < PACKET_CACHE_SIZE) {
        _count++;
    }
}

bool PacketCache::check_and_add(const Packet& packet) {
    if (packet.bad_packet) {
        return false;
    }

    if (contains(packet)) {
        return true;
    }

    add(packet);
    return false;
}

void PacketCache::clear() {
    _head = 0;
    _count = 0;
}

size_t PacketCache::count() const {
    return _count;
}
