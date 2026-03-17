#ifndef ARGUS_ENDIAN_H
#define ARGUS_ENDIAN_H

#include <stdint.h>
#include <string.h>

#define ARGUS_LITTLE_ENDIAN 1234
#define ARGUS_BIG_ENDIAN    4321

#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
#  if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#    define ARGUS_HOST_ENDIAN ARGUS_LITTLE_ENDIAN
#  else
#    define ARGUS_HOST_ENDIAN ARGUS_BIG_ENDIAN
#  endif
#else
#  define ARGUS_HOST_ENDIAN ARGUS_LITTLE_ENDIAN
#endif

static inline uint16_t argus_bswap16(uint16_t v)
{
    return (uint16_t)((v >> 8) | (v << 8));
}

static inline uint32_t argus_bswap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) <<  8) |
           ((v & 0x00FF0000u) >>  8) |
           ((v & 0xFF000000u) >> 24);
}

static inline uint64_t argus_bswap64(uint64_t v)
{
    return ((uint64_t)argus_bswap32((uint32_t)(v & 0xFFFFFFFFu)) << 32) |
           (uint64_t)argus_bswap32((uint32_t)(v >> 32));
}

static inline uint16_t argus_read_u16_le(const uint8_t *p)
{
    uint16_t v;
    memcpy(&v, p, 2);
#if ARGUS_HOST_ENDIAN == ARGUS_BIG_ENDIAN
    v = argus_bswap16(v);
#endif
    return v;
}

static inline uint16_t argus_read_u16_be(const uint8_t *p)
{
    uint16_t v;
    memcpy(&v, p, 2);
#if ARGUS_HOST_ENDIAN == ARGUS_LITTLE_ENDIAN
    v = argus_bswap16(v);
#endif
    return v;
}

static inline uint32_t argus_read_u32_le(const uint8_t *p)
{
    uint32_t v;
    memcpy(&v, p, 4);
#if ARGUS_HOST_ENDIAN == ARGUS_BIG_ENDIAN
    v = argus_bswap32(v);
#endif
    return v;
}

static inline uint32_t argus_read_u32_be(const uint8_t *p)
{
    uint32_t v;
    memcpy(&v, p, 4);
#if ARGUS_HOST_ENDIAN == ARGUS_LITTLE_ENDIAN
    v = argus_bswap32(v);
#endif
    return v;
}

static inline uint64_t argus_read_u64_le(const uint8_t *p)
{
    uint64_t v;
    memcpy(&v, p, 8);
#if ARGUS_HOST_ENDIAN == ARGUS_BIG_ENDIAN
    v = argus_bswap64(v);
#endif
    return v;
}

static inline uint64_t argus_read_u64_be(const uint8_t *p)
{
    uint64_t v;
    memcpy(&v, p, 8);
#if ARGUS_HOST_ENDIAN == ARGUS_LITTLE_ENDIAN
    v = argus_bswap64(v);
#endif
    return v;
}

#endif
