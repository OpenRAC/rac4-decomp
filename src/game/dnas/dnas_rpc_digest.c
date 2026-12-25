/* cflags: @ee296 -O2 -G0 -Wa,-G0 -fno-gcse */
#include "pal/l00_random.h"
#include "common.h"
#include "names/game.h"
extern s32 dnas_random(void);

typedef enum MenuRecordBank {
    MENU_RECORD_BANK_FIRST,
    MENU_RECORD_BANK_SECOND
} MenuRecordBank;

extern u8 D_L00_003CA108[];
extern u8 D_L00_004A8238[];

static inline u8 menu_record_mask_byte(MenuRecordBank bank, s32 index)
{
    if (bank == MENU_RECORD_BANK_SECOND) {
        return D_L00_004A8238[index];
    }
    return D_L00_003CA108[index];
}

/* Prepare three blocks, mask the trailing pair, then hash and overwrite the buffer. */
extern void func_003F7890(u8 *data, s32 size, u8 *output);

static inline void hash_masked_blocks(const u8 *first, const u8 *second, u8 *output, MenuRecordBank bank, s32 (*next_value)(void), void (*hash)(u8 *, s32, u8 *)) {
    u8 data[48];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    u8 *pair;
    u8 *base;
    u8 *start;
    u8 *middle;
    u8 *end;

    start = data;
    for (i = 0; i < 16; i++) {
        start[i] = first[i];
    }
    middle = data + 16;
    for (j = 0; j < 16; j++) {
        middle[j] = second[j];
    }
    end = data + 32;
    for (k = 0; k < 16; k++) {
        end[k] = first[k];
    }
    m = 0;
    pair = data + 32;
    for (; m < 16; m++, pair++) {
        u8 left = pair[-16];
        u8 right = pair[0];
        u8 mask = menu_record_mask_byte(bank, m);
        pair[-16] = left ^ mask;
        pair[0] = right ^ mask;
    }
    hash(data, 48, output);
    base = data;
    for (n = 0; n < 48; n++) {
        base[n] = random_byte_from(next_value());
    }
}

/* Joins first, second and first again into 48 bytes, XORs the last two blocks with the mask of
   the chosen bank, hashes them into output and overwrites the work buffer with random bytes. */
void dnas_rpc_digest(const u8 *first, const u8 *second, u8 *output)
{
    hash_masked_blocks(first, second, output, MENU_RECORD_BANK_FIRST, dnas_random, func_003F7890);
}
