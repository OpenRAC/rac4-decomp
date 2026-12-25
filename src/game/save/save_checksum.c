#include "common.h"
#include "names/game.h"

// Folds size bytes at data into a bit-serial 16-bit checksum (poly 0x1F45).
u32 save_checksum(u8 *data, s32 size) {
    u8 *end = data + size;
    u32 crc = 0xEDB88320;
    s32 bit;

    if (data < end) {
        do {
            crc ^= *data << 8;
            data++;
            bit = 7;
            do {
                if (crc & 0x8000) {
                    crc = (crc << 1) ^ 0x1F45;
                } else {
                    crc = crc << 1;
                }
                bit--;
            } while (bit >= 0);
        } while (data < end);
    }
    return crc & 0xFFFF;
}
