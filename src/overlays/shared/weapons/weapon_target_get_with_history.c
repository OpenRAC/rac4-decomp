#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct Type1 { s32 v[3]; } Type1;
typedef struct Type2 { u8 pad[0x20]; u8 state; } Type2;

extern f32 *func_L00_005EAC30(Type2 *);
extern Type2 *func_L00_005EEF50(u128, u128, s32 *, Type2 **, s32, f32, f32, f32, s32, f32, f32, s32, s32 *, s32, s32, s32, s32);
extern Type2 *target_list_search_cone(u128, u128, s32, s32 *, s32, s32, f32, f32, f32, s32, f32, f32, s32, s32 *, s32);
extern s32 multiplayer_match_mode;
extern s32 game_frame_count;
extern Type1 weapon_target_class_list_default;

#define P_CUR(p) (*(Type2 **)((u8 *)(p) + 0x2E94))
#define P_HIST(p) ((Type2 **)((u8 *)(p) + 0x2E98))
#define P_FRAME(p) (*(s32 *)((u8 *)(p) + 0x2EA8))

/* Pick a target for this frame: keep a live one, else query candidates and prefer recent history */
Type2 *weapon_target_get_with_history(u8 *player, u128 *a, u128 *b, s32 c, s32 d, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    Type2 *list[8];
    Type1 ids;
    s32 count;
    s32 n;
    s32 found;
    s32 i;
    s32 j;
    s32 m;
    s32 k;
    s32 i2;
    Type2 *t;
    Type2 **h;
    f32 *f;
    u8 *q;

    s32 frame = game_frame_count;

    if (P_FRAME(player) != frame) {
        P_FRAME(player) = frame;
        t = *(Type2 **)(player + 0x5F0);
        if (t != 0 && t->state != 0xFE && t->state != 0xFD) {
            f = func_L00_005EAC30(t);
            if (f != 0 && *f > 0.0f) {
                return *(Type2 **)(player + 0x5F0);
            }
        }
        count = 0;
        ids = weapon_target_class_list_default;
        n = 0;
        if (*(s32 *)(player + 0x2318) != 0xD) {
            if (multiplayer_match_mode != 1) {
                ids.v[0] = 0x2077;
            } else {
                ids.v[0] = 0x253A;
            }
            n = 1;
        }
        q = *(u8 **)(player + 0x2EF4);
        if (q == 0 || *(s16 *)(*(u8 **)(q + 0x2B0) + 0xBC) != 0x2054) {
            ids.v[n] = 0x209A;
        }
        if (multiplayer_match_mode == 0) {
            P_CUR(player) = func_L00_005EEF50(*a, *b, &count, list, 5, f0, f1, f2, d, f3, f4, c, ids.v, 1, *(s16 *)(player + 0x2F8), 0, 0);
        } else {
            P_CUR(player) = target_list_search_cone(*a, *b, *(s32 *)(player + 0x2F14), &count, 0, 0, f0, f1, f2, d, f3, f4, c, ids.v, 1);
        }
        found = count < 2;
        for (j = 0; j < count && !found; j++) {
            t = list[j];
            if (t == P_HIST(player)[0] && !(*(s32 *)(*(u8 **)(player + 0x2F00) + 0x1A4) & 3)) {
                P_CUR(player) = t;
                found = 1;
            }
        }
        for (i2 = 0; i2 < count && !found; i2++) {
            m = 0;
            for (i = 0; i < 4; i++) {
                if (list[i2] == (h = P_HIST(player))[i]) {
                    m = 1;
                }
            }
            if (!m) {
                found = 1;
                P_CUR(player) = list[i2];
            }
        }
        if (!found) {
            for (k = 3; k >= 0 && !found; k--) {
                h = P_HIST(player);
                t = h[k];
                if (t != 0 && t->state != 0xFE && t->state != 0xFD) {
                    f = func_L00_005EAC30(t);
                    if (f != 0 && *f > 0.0f) {
                        found = 1;
                        P_CUR(player) = h[k];
                    }
                }
            }
        }
        if (P_CUR(player) != 0 && P_CUR(player) != P_HIST(player)[0]) {
            h = P_HIST(player);
            m = 3;
            for (i = 0; i < 4; i++) {
                if (h[i] == P_CUR(player)) {
                    m = i;
                }
            }
            for (i = m; i > 0; i--) {
                h[i] = h[i - 1];
            }
            P_HIST(player)[0] = P_CUR(player);
        }
    }
    return P_CUR(player);
}
