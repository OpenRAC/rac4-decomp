/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 -fno-gcse @divpad */
#include "common.h"

#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void damage_record_init(void *, u8 *, s32, vu0_q, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 aim_marker_follow_trace(u8 *, u8 *);
extern void station_boss_shot_explode(u8 *, u8 *);
extern void moby_set_state(u8 *, s32, s32);

extern u8 *hero_pointers_short[];
extern CollContext trace_result_short;

static __inline__ s32 func_L01_005104E8_check(CollContext *context)
{
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Traces the segments of the shot's recorded path from the newest back and, on an accepted hit,
   explodes the shot and moves it to state 3. */
void station_boss_shot_trace_trail(u8 *moby)
{
    vu0_q scratch[1];
    vu0_q distance[1];
    struct { vu0_q f0, f10; u8 f20[8]; s32 f28; } query;
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *trail;
    vu0_q *point;
    vu0_q direction;
    s32 i;

    if (!vars || !moby || moby[0x20] == 0xFE || moby[0x20] == 0xFD ||
        (*(u16 *)(moby + 0x34) & 2))
        return;

    trail = vars + 0x450;
    {
        vu0_q b;
        vu0_q lenSq;
        vu0_q v;
        vu0_q dist;

        point = *(vu0_q **)(trail + 4) + *(s32 *)(trail + 0x14);
        b = *point;
        __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(lenSq));
        v = *(vu0_q *)(vars + 0x480);
        __asm__("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(b));
        do {
            __asm__("vmul.xyzw %0, %0, %0" : "+j"(v));
        } while (0);
        __asm__("vadday.x ACC, %1, %1y\n\t"
                "vmaddz.x %0, %0, %1z"
                : "+j"(lenSq) : "j"(v));
        __asm__("vsqrt Q, %0x" : : "j"(lenSq));
        scratch[0] = lenSq;
        __asm__("vwaitq");
        __asm__("vaddq.x %0, $vf0, Q" : "=j"(dist));
        distance[0] = dist;
    }

    {
        union { f32 f; s32 i; } scale;
        vu0_q scale_v;
        vu0_q orig;
        vu0_q sq;
        vu0_q lenSq;
        s32 norm;

        scale.f = 1.5f;
        __asm__("vmaxw.xyzw %0, $vf0, $vf0w\n\t"
                "qmtc2.ni %2, %1"
                : "=j"(lenSq), "=j"(scale_v) : "r"(scale.i));
        orig = *(vu0_q *)(vars + 0x40);
        __asm__("vmove.xyzw %0, %1" : "=j"(direction) : "j"(orig));
        __asm__("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(direction));
        __asm__("vadday.x ACC, %1, %1y\n\t"
                "vmaddz.x %0, %0, %1z"
                : "+j"(lenSq) : "j"(sq));
        __asm__("vrsqrt Q, %2x, %1x\n\t"
                "qmfc2.ni %0, %1"
                : "=r"(norm) : "j"(lenSq), "j"(scale_v));
        scratch[0] = lenSq;
        if (norm) {
            __asm__("vwaitq");
            __asm__("vmulq.xyz %0, %1, Q" : "=j"(direction) : "0"(orig));
        } else {
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(direction));
        }
    }

    damage_record_init(&query, moby, 0x80001, direction, *(f32 *)(vars + 0x14));
    query.f28 = *(s32 *)(vars + 4);
    for (i = 0; i < *(s32 *)(trail + 0x10) - 1; i++) {
        s32 count = *(s32 *)(trail + 0xC);
        vu0_q *points = *(vu0_q **)(trail + 4);
        s32 current = (*(s32 *)(trail + 0x14) + count - i) % count;
        vu0_q *second;
        s32 index = *(s32 *)(vars + 8);
        u8 *arg = *(u8 **)(moby + 0xB8);
        s32 hit;

        point = points + current;
        second = points + (current + count - 1) % count;
        if (index >= 0) {
            u8 *p;
            do {
                p = hero_pointers_short[index];
            } while (0);
            if (p != 0)
                index = *(s32 *)(p + 0x2F14);
            else
                index = -1;
        } else {
            index = -1;
        }
        player_mobys_restore_collision_except(index);
        hit = coll_test_line(point, second, 0x1000, arg, (s32)&query);
        if (hit) {
            if (func_L01_005104E8_check(&trace_result_short)) {
                u8 *other = trace_result_short.entry;
                if ((u8)(other[0x20] ^ 3) == 0) {
                    moby_set_state(other, 4, -1);
                }
            }
        }
        player_mobys_clear_collision();
        if (hit && aim_marker_follow_trace(moby, vars)) {
            station_boss_shot_explode(moby, vars);
            *(u8 **)(vars + 0x2C) = moby;
            moby_set_state(moby, 3, -1);
            return;
        }
    }
}
