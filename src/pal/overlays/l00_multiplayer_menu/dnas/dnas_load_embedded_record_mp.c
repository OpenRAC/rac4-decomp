/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "pal/l00_random.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 f0[8];
    u8 f8[8];
    u8 f10[184];
} DnasEmbeddedRecord;

extern DnasEmbeddedRecord dnas_embedded_records[];
extern s32 dnas_des_cbc_decrypt_uncalled(void *a0, void *a1, u8 *a2, void *a3, s32 t0);

/* Overwrite the 200-byte record buffer with random bytes. */
static inline void scrub_record(u8 *buffer)
{
    s32 i;

    for (i = 0; i < 200; i++) {
        buffer[i] = random_byte_from(dnas_random_mp());
    }
}

/* Read record slot `index` into a stack buffer, copy its payload out, then scrub the buffer. */
s32 dnas_load_embedded_record_mp(s32 index, u8 *output, u32 *size)
{
    u8 buffer[200];
    DnasEmbeddedRecord *slot;
    u32 length;
    u32 i;
    u8 *payload;

    slot = &dnas_embedded_records[index];
    if (dnas_des_cbc_decrypt_uncalled(slot->f10, slot, buffer, slot->f8, 0x17) < 0) {
        return -1;
    }
    length = (buffer[4] << 24) | (buffer[5] << 16) | (buffer[6] << 8) | buffer[7];
    *size = length;
    if (length > 0xB0) {
        scrub_record(buffer);
        return -1;
    }
    payload = buffer + 8;
    for (i = 0; i < *size; i++) {
        output[i] = payload[i];
    }
    scrub_record(buffer);
    return 0;
}
