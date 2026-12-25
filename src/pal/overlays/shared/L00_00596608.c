#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"

extern s32 D_00171DB8[];
extern u8 D_001721E0[];
extern s8 D_L00_0023BF91[];
extern s32 D_0021DE3C;
extern s32 match_setup;
s32 D_0021E258 = 0;
s32 D_0021E25C = 0;
extern s32 is_multiplayer;
extern s32 level_frame_count;
extern s32 sce_gs_sync_v(s32);
extern void func_00161D00(void);
extern void func_00162728(void);
extern void func_0015BC08(void);
extern void func_00453DF8(s32);
extern void func_00491360(void);
extern void func_L00_0059ACB0(void);
extern void func_L00_00679700(void);
extern void func_L00_0067A910(void);

/* Paces the end of a frame: steps a small state machine that waits for the timer, updates loading work and flips. */
void func_L00_00596608(void) {
    s32 timer = *(volatile s32 *)0x10000800;
    s32 lim;
    s32 done;

    lim = D_00171DB8[0] == 1 ? 0x2D00 : D_00171DB8[0] == 0 ? 0x2580 : D_00171DB8[0] == 2 ? 0x4B00 : 0;
    if (D_00171DB8[0] == 2) {
        D_0021E258 = 2;
        D_0021E25C = 0;
    } else if (is_multiplayer == 1 && match_setup == 0x1E) {
        D_0021E258 = 2;
        D_0021E25C = 0;
    } else if (D_0021E258 == 0) {
        if (lim < timer) {
            D_0021E25C = 0;
            D_0021E258 = 1;
        }
    } else if (D_0021E258 == 1) {
        if (D_0021E25C >= 2) {
            D_0021E25C = 0;
            D_0021E258 = 2;
        }
    } else if (D_0021E258 == 2) {
        if (D_0021E25C >= 4 && !(lim < timer)) {
            D_0021E25C = 0;
            D_0021E258 = 3;
        }
    } else if (D_0021E258 == 3) {
        D_0021E258 = 0;
        D_0021E25C = 0;
    }
    D_0021E25C++;
    if (D_0021E258 == 0) {
        sce_gs_sync_v(0);
        level_frame_count++;
    } else if (D_0021E258 == 1) {
        level_frame_count++;
    } else if (D_0021E258 == 2) {
        done = 0;
        if (lim < timer) {
            D_0021E25C = 0;
        }
        if (D_0021DE3C == 0) {
            func_00161D00();
            func_00491360();
            if (D_00171DB8[0] != 2) {
                if (match_setup == 0x1E) {
                    D_001721E0[0x1680] = 1;
                    func_00162728();
                    func_0015BC08();
                }
                func_L00_00679700();
                done = 1;
                func_00161D00();
                D_001721E0[0x1680] = 0;
                func_L00_0059ACB0();
                func_00161D00();
                if (match_setup == 0x1E) {
                    s32 end = D_00171DB8[0] != 0 ? 0x5352 : 0x456E;
                    s32 now = *(volatile s32 *)0x10000800;

                    if (now < end) {
                        s32 volume = (end - now) * 127 / 4;
                        s32 i;

                        for (i = 0; i < 4; i++) {
                            func_00161D00();
                            func_00453DF8(volume);
                            if (end < *(volatile s32 *)0x10000800) {
                                break;
                            }
                        }
                    }
                }
            }
        } else if (D_0021DE3C == 2) {
            if (D_L00_0023BF91[0] == 0) {
                func_00491360();
                func_L00_0067A910();
            }
        }
        if (!done) {
            func_L00_0059ACB0();
        }
        if (D_00171DB8[0] == 2 && timer < (s32)((u32)lim >> 1)) {
            sce_gs_sync_v(0);
        }
        sce_gs_sync_v(0);
        level_frame_count++;
    } else if (D_0021E258 == 3) {
        sce_gs_sync_v(0);
        sce_gs_sync_v(0);
        level_frame_count++;
    }
}
