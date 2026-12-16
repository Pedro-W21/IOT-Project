#include "route_cache.h"

RouteCache::RouteCache() {
    cache_size = 0;
    current_idx = 0;
    for (uint8_t i = 0; i<ROUTE_CACHE_SIZE; i++) {
        cache[i].purged = true;
    }
}

bool RouteCache::insert(RouteCacheEntry entry) {
    bool already_present = false;
    uint8_t already_idx = 0;
    for (uint8_t i = 0; i<ROUTE_CACHE_SIZE; i++) {
        if (cache[i].destination == entry.destination && !cache[i].purged) {
            already_present = true;
            already_idx = i;
        }
    }

    if (already_present) {
        cache[already_idx] = entry;
        return true;
    }

    for (uint8_t i = 0; i<ROUTE_CACHE_SIZE; i++) {
        uint8_t idx = current_idx;
        current_idx += 1;
        if (current_idx == ROUTE_CACHE_SIZE) {
            current_idx = 0;
        }
        if (cache[idx].purged) {
            cache[idx] = entry;
            return false;
        }
    }
    cache[current_idx] = entry;
    return false;
}

RouteCacheEntry RouteCache::get(AddressSize destination) {
    for (uint8_t i = 0; i<ROUTE_CACHE_SIZE; i++) {
        if (!cache[i].purged && cache[i].destination == destination) {
            return cache[i];
        }
    }
}

bool RouteCache::contains(AddressSize destination) {
    for (uint8_t i = 0; i<ROUTE_CACHE_SIZE; i++) {
        if (!cache[i].purged && cache[i].destination == destination) {
            return true;
        }
    }
    return false;
}

bool RouteCache::remove(AddressSize destination) {
    for (uint8_t i = 0; i<ROUTE_CACHE_SIZE; i++) {
        if (!cache[i].purged && cache[i].destination == destination) {
            cache[i].purged = true;
            return true;
        }
    }
    return false;
}