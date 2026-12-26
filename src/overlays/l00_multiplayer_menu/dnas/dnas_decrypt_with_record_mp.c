/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "pal/l00_random.h"
#include "names/levels.h"

extern s32 dnas_seed_from_clock_mp(void);
extern s32 dnas_load_embedded_record_mp(s32 index, u8 *output, u32 *size);
/* Level 00's second copy of `dnas_rsa_decrypt_block_mp`'s code (the catalogue gives the first, at 0x00534BD8, that name). */
extern s32 dnas_rsa_decrypt_block_mp(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, u32 t1, s32 *t2);

/* Overwrite a 0xB0-byte payload buffer with random bytes. */
static inline void scrub_payload(u8 *buffer)
{
    s32 i;

    for (i = 0; i < 0xB0; i++) {
        buffer[i] = random_byte_from(dnas_random_mp());
    }
}

/* Load record slot `slot` - 0x46 (slots 0x46..0x63), pass its payload to `dnas_rsa_decrypt_block_mp`, then scrub the copy. */
s32 dnas_decrypt_with_record_mp(s32 handle, s32 slot, s32 *result, s32 arg)
{
    u8 payload[0xB0];
    u32 size;
    s32 ret;

    dnas_seed_from_clock_mp();
    if ((u32)(slot - 0x46) >= 0x1E) {
        return -1;
    }
    if (dnas_load_embedded_record_mp(slot - 0x46, payload, &size) < 0) {
        return -1;
    }
    ret = dnas_rsa_decrypt_block_mp(handle, 0x80, (s32)payload, size, arg, 0x80, result);
    scrub_payload(payload);
    return ret;
}
