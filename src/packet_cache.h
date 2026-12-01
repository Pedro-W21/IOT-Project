#include <cstddef>
#include <cstdint>
#include "packet.h"

constexpr size_t PACKET_CACHE_SIZE = 64;

struct PacketCacheEntry {
    AddressSize source_address;
    AddressSize destination_address;
    uint16_t packet_number;
    bool empty_destination;
};

class PacketCache {
    public:
        PacketCache();
        bool contains(const Packet& packet) const; // check d’existence dans le cache
        void add(const Packet& packet); // rajout d’entrée dans le cache
        bool check_and_add(const Packet& packet); // check existence + ajout dans le cache
        void clear(); // vide le cache
        size_t count() const; // nombre d'entrées stockées 
    private:
        PacketCacheEntry _entries[PACKET_CACHE_SIZE];
        size_t _head; // index d'écriture
        size_t _count; // pour ne pas lire les cases vides à l'initialisation
};
