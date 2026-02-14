#ifndef SHA256_H
#define SHA256_H

#include <string>
#include <vector>

class SHA256 {
public:
    static std::string hash(const std::string& input);

private:
    static const unsigned int k[64];
    static std::string to_hex(unsigned char* data, int len);
    static void transform(const unsigned char* message, unsigned int block_nb);
    static void init();
    static void update(const unsigned char* data, unsigned int len);
    static void final(unsigned char* hash);

    typedef unsigned char uint8;
    typedef unsigned int uint32;
    typedef unsigned long long uint64;

    static uint32 m_state[8];
    static uint32 m_datalen;
    static uint64 m_bitlen;
    static uint8 m_data[64];
};

#endif // SHA256_H
