#include "packet.h"

struct RouteCacheEntry {
    AddressSize destination;
    AddressSize full_route[32];
    uint8_t route_length;
    bool purged;
};

const static uint8_t ROUTE_CACHE_SIZE = 20;

class RouteCache {
    public:
        RouteCache();
        /// @brief adds an entry to the cache or updates an existing one for that destination
        /// @param entry 
        /// @return if the entry existed or not before
        bool insert(RouteCacheEntry entry);
        
        /// @brief checks if a destination has an entry in the cache
        /// @param destination 
        /// @return true if the cache has an entry for that destination, false otherwise
        bool contains(AddressSize destination);

        /// @brief remove the destination entry from the cache if it existed beforehand
        /// @param destination 
        /// @return true if the cache had an entry, false otherwise
        bool remove(AddressSize destination);

        /// @brief returns the entry for this destination if it exists
        /// @param destination 
        /// @return 
        RouteCacheEntry get(AddressSize destination);

        uint8_t cache_size;
        uint8_t current_idx;
        RouteCacheEntry cache[ROUTE_CACHE_SIZE];
};