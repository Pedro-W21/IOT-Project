#include "packet.h"

Packet::Packet(
    AddressSize source_address,
    uint16_t packet_number,
    bool is_ack,
    uint8_t payload_size,
    uint8_t *payload,
    bool direct_path,
    uint8_t path_length,
    AddressSize *path,
    bool has_destination,
    AddressSize destination,
    uint8_t hop_limit
) {
    bad_packet = false;
    dynamic_byte = 0;
    _hop_limit = 0;
    header_size = 5;
    if (direct_path) {
        if (path_length < 32) {
            _direct_path = true;
            _has_destination = true;
            dynamic_byte |= 0b10000000;
            _path_length = path_length;
            dynamic_byte |= path_length;
            // destination is implied when you have a path
            header_size += 1;
            _destination_adress = destination;
            _phy_packet[5] = destination;
            for (int i = 0; i<path_length; i++) {
                _phy_packet[i + header_size] = path[i];
            }
            header_size += path_length;
        }
        else {
            bad_packet = true;
        }
    }
    else {
        _direct_path = false;
        if (has_destination) {
            if (hop_limit < 64) {
                _phy_packet[5] = destination;
                _destination_adress = destination;
                _has_destination = true;
                dynamic_byte |= 0b01000000;
                dynamic_byte |= hop_limit;
                _path_length = path_length;
                _hop_limit = hop_limit;
                header_size += 1;
                for (int i = 0; i<path_length; i++) {
                    _phy_packet[i + header_size] = path[i];
                }
                header_size += path_length;
            }
            else {
                bad_packet = true;
            }
            
        }
        else {
            _path_length = path_length;
            for (int i = 0; i<path_length; i++) {
                _phy_packet[i + header_size] = path[i];
            }
            _has_destination = false;
            header_size += path_length;
        }
    }
    _phy_packet[0] = dynamic_byte;
    _source_adress = source_address;
    _phy_packet[1] = source_address;
    _packet_number = packet_number;
    uint16_t packet_number_bits = 0;
    _is_ack = is_ack;
    packet_number_bits = (packet_number_bits | (((uint16_t) is_ack) << 15));
    if (!_direct_path) {
        packet_number_bits = packet_number_bits | (packet_number & 0b0000001111111111);
        packet_number_bits = (packet_number_bits | (((uint16_t) _path_length) << 10));
    }
    _phy_packet[2] = (uint8_t) (packet_number_bits >> 8);
    _phy_packet[3] = (uint8_t) packet_number_bits;
    if (payload_size <= 255 - header_size) {
        _payload_size = payload_size;
        _phy_packet[4] = payload_size;
    }
    else {
        bad_packet = true;
    }
    for (int i = 0; i<header_size; i++) {
        _phy_packet[i + header_size] = payload[i];
    }
    total_size = header_size + _payload_size;
}

Packet::Packet(uint8_t packet_size, uint8_t *phy_packet) {
    // Check if larger than minimum header size, if not it's a bad packet
    bad_packet = false;
    _hop_limit = 0;
    total_size = packet_size;
    header_size = 5;
    if (packet_size >= 5) {
        dynamic_byte = phy_packet[0];
        _source_adress = phy_packet[1];
        _payload_size = phy_packet[4];
        if (packet_size >= 6) {
            _has_destination = true;
            _destination_adress = phy_packet[5];
            header_size = 6;
            _direct_path = (bool) ((dynamic_byte >> 7) & 1);
            if (_direct_path) {
                _path_length = (dynamic_byte & 0b00111111);
                header_size = 6 + _path_length;
            }
            else {
                _hop_limit = (dynamic_byte & 0b00111111);
            }
        }
        else {
            _has_destination = false;
        }

        uint16_t packet_number_bits = (((uint16_t) phy_packet[2]) << 8) + ((uint16_t) phy_packet[3]);
        _is_ack = (bool) ((packet_number_bits & 0b1000000000000000) >> 15);
        if (!_direct_path) {
            _packet_number = packet_number_bits & 0b0000001111111111;
            _path_length = (uint8_t) ((packet_number_bits & 0b0111110000000000) >> 10);
            header_size = header_size + _path_length;
        }
        else {
            _packet_number = packet_number_bits & 0b0111111111111111;
        }
        for (int i = 0; i<packet_size; i++) {
            _phy_packet[i] = phy_packet[i];
        }

    }
    else {
        bad_packet = true;
    }
}

static Packet discovery_packet(AddressSize source_address, uint16_t packet_number, uint8_t hop_limit) {
    Packet pkt = Packet(source_address, packet_number, false, 0, nullptr, false, 0, nullptr, false, 0, hop_limit);
    return pkt;
}

bool Packet::equal_to(Packet other) {
    bool identical_phy = true;
    for (int i = 0; i<this->total_size; i++) {
        if (this->_phy_packet[i] != other._phy_packet[i]) {
            identical_phy = false;
        }
    }
    return this->bad_packet == other.bad_packet
        && this->dynamic_byte == other.dynamic_byte
        && this->_destination_adress == other._destination_adress
        && this->_direct_path == other._direct_path
        && this->_has_destination == other._has_destination
        && this->_hop_limit == other._hop_limit
        && this->_packet_number == other._packet_number
        && this->_path_length == other._path_length
        && this->_payload_size == other._payload_size
        && this->_source_adress == other._source_adress
        && this->total_size == other.total_size
        && identical_phy;

}

uint8_t Packet::get_in_payload(uint8_t idx) {
    if (idx < _payload_size) {
        return _phy_packet[header_size + idx];
    }
    else {
        return 0;
    }
} 

uint8_t Packet::get_hop_limit() {
    return _hop_limit;
}

uint16_t Packet::get_packet_number_with_ack() {
    return _packet_number + (((uint16_t) _is_ack) << 15);
}

void Packet::update_hop_limit() {
    if (_hop_limit != 0) {
        _hop_limit -= 1;
        if (!_direct_path) {
            this->_phy_packet[0] &= 0b00111111;
            this->_phy_packet[0] |= _hop_limit;
        }
    }
}

uint8_t Packet::max_path_length() {
    uint8_t absolute_max = 255 - (header_size + _payload_size);
    if (absolute_max >= 32) {
        return 32;
    }
    else {
        return absolute_max;
    }
}

void Packet::add_to_path(AddressSize node_addr) {
    if (max_path_length() > 0) {
        for (uint8_t i = 0; i<_payload_size; i++) {
            uint8_t new_phy_idx = header_size + (_payload_size - i);
            uint8_t old_phy_idx = header_size + (_payload_size - i - 1);
            _phy_packet[new_phy_idx] = _phy_packet[old_phy_idx];
        }
        _phy_packet[header_size] = node_addr;
        _path_length += 1;
        if (_direct_path) {
            _phy_packet[0] &= 0b11000000;
            _phy_packet[0] |= _path_length;
        }
        else {
            _phy_packet[2] &= 0b10000011;
            _phy_packet[2] |= _path_length << 2;
        }
        header_size += 1;
        total_size += 1;
    }
}

uint8_t Packet::get_in_path(uint8_t idx) {
    if (_path_length > 0) {
        return _phy_packet[header_size - _path_length + idx];
    }
    else {
        return 0;
    }
}


uint8_t Packet::dequeue_path() {
    if (_path_length > 0) {
        uint8_t path_start = header_size - _path_length;
        uint8_t dequeued = _phy_packet[path_start];
        uint8_t full_size = _path_length+_payload_size;
        for (uint8_t i = 0; i<(_path_length+_payload_size); i++) {
            uint8_t old_phy_idx = path_start + (full_size - i);
            uint8_t new_phy_idx = path_start + (full_size - i - 1);
            _phy_packet[new_phy_idx] = _phy_packet[old_phy_idx];
        }
        _path_length -= 1;
        if (_direct_path) {
            _phy_packet[0] &= 0b11000000;
            _phy_packet[0] |= _path_length;
        }
        else {
            _phy_packet[2] &= 0b10000011;
            _phy_packet[2] |= _path_length << 2;
        }
        header_size -= 1;
        total_size -= 1;
        return dequeued;
    }
    else {
        return 0;
    }
}