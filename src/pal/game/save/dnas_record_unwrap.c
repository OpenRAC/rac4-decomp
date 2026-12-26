#include "common.h"
#include "names/pal/game.h"

typedef struct DnasBlock {
    s32 size;
    u32 checksum;
    u8 data[1];
} DnasBlock;

extern u32 save_checksum(u8 *arg0, s32 arg1);
/* The menu and frontend use the save service wrappers. Outside level 00,
 * the level images bind these calls to four consecutive BSS slots. */
extern s32 dnas_api_start(void);
extern s32 dnas_decrypt_file_get_length(s32, u8 *, u32 *);
extern s32 dnas_decrypt_file_in_place(s32, u32, u8 *);
extern s32 dnas_api_stop(void);

/* Checks the checksum of the block at block, then hands its data to the
 * `dnas_api_start`/func_003F1038/func_003F1978/func_003F1020__pal sequence; *result gets
 * each step's result. On failure the block_size bytes of the block are cleared and
 * an error code (1, 4, 5, 6, 7) is returned; 9 on a bad checksum. */
s32 dnas_record_unwrap(DnasBlock *block, u32 block_size, s32 *result)
{
    s32 error = 0;
    u8 *data = block->data;
    s32 data_size = block->size;
    u32 record_size;
    u32 i;
    s32 close_result;

    if (block->checksum != save_checksum(data, data_size)) {
        *result = 0;
        return 9;
    }
    *result = dnas_api_start();
    if (*result == 0) {
        u32 err = 0x80000000;

        *result = dnas_decrypt_file_get_length(data_size, data, &record_size);
        if (*result & err) {
            error = 4;
        } else if (block_size - 8 < record_size) {
            *result = record_size;
            error = 7;
        } else {
            *result = dnas_decrypt_file_in_place(data_size, record_size, data);
            if (*result & err) {
                error = 5;
            } else {
                *result = record_size;
            }
        }
        close_result = dnas_api_stop();
        if (close_result < 0 && error == 0) {
            *result = close_result;
            error = 6;
        }
    } else {
        error = 1;
    }
    if (error != 0) {
        for (i = 0; i < block_size; i++) {
            ((u8 *)block)[i] = 0;
        }
    }
    return error;
}
