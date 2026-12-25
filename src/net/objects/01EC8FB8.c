#include "common.h"
#include "names/net.h"

s32 dme_free_slot(s32);
extern s32 D_1B6A50_[];
#define D_1B6A50 (D_1B6A50_[0])

/* Frees the record of one client index. */
void func_01EC8FB8(s32 connection, s32 client_index) {
    if (((u32) client_index < 0x100U) && (connection != 0)) {
        dme_free_slot(D_1B6A50 + (client_index * 4));
    }
}
