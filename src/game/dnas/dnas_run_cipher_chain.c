/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/game.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

/* one step's two operands */
typedef struct {
    u8 first[8];
    u8 second[8];
} StepPair;

extern s32 dnas_des_cbc_encrypt(void *, void *, void *, void *, s32);
extern s32 dnas_des_cbc_decrypt_blocks(void *, void *, void *, void *, s32);

/* Run the chain of steps that next holds over value: step 0 ends it, next[step] follows step. A last
 * pass applies first and second. Return zero or -1. */
s32 dnas_run_cipher_chain(StepPair *pairs, u8 *value, u8 *first, u8 *second, u8 *next, u8 *key) {
    s32 ret;
    u32 step;

    DNAS_BEGIN(func_003F40C8, 0, func_00404B10);
    step = next[0];
    for (;;) {
        switch (step) {
        case 0:
            if (dnas_des_cbc_decrypt_blocks(value, key, value, key + 8, 0x15) < 0) {
                ret = -1;
                goto done;
            }
        case 1:
        case 2:
        case 3:
            if (dnas_des_cbc_encrypt(value, pairs[step].second, value, pairs[step].first, 0x15) < 0) {
                ret = -1;
                goto done;
            }
            break;
        case 5:
            if (dnas_des_cbc_encrypt(value, key + 4, value, key + 12, 0x15) < 0) {
                ret = -1;
                goto done;
            }
        case 4:
        case 6:
        case 7:
            if (dnas_des_cbc_decrypt_blocks(value, pairs[step].first, value, pairs[step].second, 0x15) < 0) {
                ret = -1;
                goto done;
            }
            break;
        }
        if (step != 0) {
            step = next[step];
            continue;
        }
        break;
    }
    ret = dnas_des_cbc_encrypt(value, first, value, second, 0x15) < 0 ? -1 : 0;
done:
    DNAS_END(func_003F40C8, 0, func_00404B10);
    return ret;
}
