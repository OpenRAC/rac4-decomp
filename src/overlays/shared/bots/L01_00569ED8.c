#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 D_0021E924 = 0;
extern u8 *game_frame_count;
s32 SSL_state(void *);
void func_L01_0056A978(void *, s32);
void func_L01_0056AA58(void *, s32);
s32 func_L01_0056B748(void *);
s32 func_L01_0056B900(void);
s32 func_L01_0056D560(void *);
s32 moby_list_get(void *, s32);
void cell_list_clear(void *);
void cell_list_copy(void *, void *);
s32 func_L01_005724C8(void *, void *, void *, void *);
s32 func_L01_005725D0(void *);
s32 func_L01_00572AE0(void *);
s32 func_L01_00572B08(void *, u16, void *, u16);
extern s32 tactical_queries[];
void func_L01_0056AAF8(void);
void func_L01_0056AD80(void);

/* Runs the squad's background map update over several frames: starts a request and adds its
   members and wave areas, and when it completes stores the result in one of two buffers,
   alternating between them. */
void func_L01_00569ED8(u8 *squad) {
    void *cb;
    void *s3;
    void *s2;
    s32 i;
    u8 *wave;
    u8 which;

    if (squad == 0) {
        return;
    }
    if (func_L01_0056B900() == 0) {
        return;
    }
    s3 = squad + 0x340;
    if (*(void **)(squad + 0x3F8) == 0) {
        cell_list_clear(s3);
        if (func_L01_005725D0(squad + 0x3F8) == 0 ||
            func_L01_00572B08(*(void **)(squad + 0x3F8), *(u16 *)(squad + 0x3E2),
                              game_frame_count + (D_0021E924 + 1), D_0021E924) == 0) {
            *(void **)(squad + 0x3F8) = tactical_queries;
            func_L01_00572B08(tactical_queries, *(u16 *)(squad + 0x3E2),
                              game_frame_count + (D_0021E924 + 1), 1);
        }
        if (SSL_state(squad + 0xD0) != 0) {
            for (i = 0; i < SSL_state(squad + 0xD0); i++) {
                func_L01_0056AA58(squad, moby_list_get(squad + 0xD0, i));
            }
        }
        if (*(s32 *)(squad + 0x3E4) != -1) {
            func_L01_0056A978(squad, *(s32 *)(squad + 0x3E4));
        }
        for (wave = *(u8 **)(squad + 0x3F0); wave != 0; wave = *(u8 **)(wave + 0x1AC)) {
            if (*(s32 *)(wave + 0x1B4) != -1 && func_L01_0056B748(wave) == 0 &&
                func_L01_0056D560(wave) != 0) {
                func_L01_0056A978(squad, *(s32 *)(wave + 0x1B4));
            }
        }
        if (*(void **)(squad + 0x3F8) == 0) {
            return;
        }
    }
    which = squad[0x3E0];
    if (which == 0) {
        cb = func_L01_0056AAF8;
    } else if (which == 1) {
        cb = func_L01_0056AD80;
    }
    if (func_L01_005724C8(*(void **)(squad + 0x3F8), cb, s3, squad) != 0) {
        which = squad[0x3E0];
        if (which == 0) {
            cell_list_copy(squad + 0x200, s3);
        } else if (which == 1) {
            cell_list_copy(squad + 0x2A0, s3);
        }
        func_L01_00572AE0(*(void **)(squad + 0x3F8));
        *(void **)(squad + 0x3F8) = 0;
        squad[0x3E0] = (squad[0x3E0] + 1) & 1;
    }
}
