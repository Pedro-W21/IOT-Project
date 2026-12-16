#include <cstdint>

using AddressSize = uint8_t;

class Packet {
    public:
        /// @brief Full Packet constructor
        /// @param source_address 
        /// @param packet_number 
        /// @param is_ack 
        /// @param payload_size 
        /// @param payload 
        /// @param direct_path 
        /// @param path_length 
        /// @param path 
        /// @param has_destination 
        /// @param destination 
        /// @param hop_limit 
        Packet(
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
        );

        /// @brief Constructor for packets decoded from a byte array
        /// @param packet_size 
        /// @param phy_packet 
        Packet(
            uint8_t packet_size,
            uint8_t *phy_packet
        );

        /// @brief Quick constructor for "discovery" packets with no payload, nothing extra
        /// @param source_address 
        /// @param packet_number 
        /// @param hop_limit 
        static Packet discovery_packet(
            AddressSize source_address,
            uint16_t packet_number,
            uint8_t hop_limit
        );
        bool equal_to(Packet other);
        uint8_t get_in_payload(uint8_t idx);
        uint8_t get_hop_limit();
        uint16_t get_packet_number_with_ack();

        void add_to_path(AddressSize node_addr);
        uint8_t dequeue_path();
        uint8_t max_path_length();
        uint8_t get_in_path(uint8_t idx);
        void update_hop_limit();

        uint8_t _phy_packet[255];

        uint8_t dynamic_byte;
        uint8_t _payload_size;
        AddressSize _source_adress;
        uint16_t _packet_number;
        bool _is_ack;

        uint8_t header_size;
        uint8_t total_size;

        /// both derived from dynamic byte when reading a packet, dynamic byte is derived from those when creating a packet
        bool _direct_path;
        uint8_t _path_length;

        bool _has_destination;
        uint8_t _hop_limit;

        bool bad_packet;
        

        /// Not guaranteed to be defined from this point
        AddressSize _destination_adress;

};