#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    s8 f20;
} Type0;

typedef struct {
    u8 pad0[0x48];
    s32 f48;
    u8 pad4C[0x6C];
    u16 fB8;
} Type1;

typedef struct {
    u8 pad0[4];
    Type1 *f4;
} Type2;

extern Type0 *match_rules;

// Updates player weapon unlock flags and syncs state field from player data.
void hero_net_sync_weapon_unlocks(u8 *arg0) {
    u8 *p;
    u16 *flags;
    s32 val;

    if (match_rules->f20 != 0) {
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xABA) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xAFE) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xB42) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xB86) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xBCA) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xC0E) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xC52) = 1;
        *(s16 *)(*(u8 **)(arg0 + 0x26E4) + 0xE2E) = 1;
    } else {
        flags = &(*(Type2 **)(arg0 + 0x2F28))->f4->fB8;
        p = *(u8 **)(arg0 + 0x26E4);
        if (*flags & 0x4) {
            *(s16 *)(p + 0xABA) = 1;
        } else {
            *(s16 *)(p + 0xABA) = 0;
        }
        if (*flags & 0x8) {
            *(s16 *)(p + 0xAFE) = 1;
        } else {
            *(s16 *)(p + 0xAFE) = 0;
        }
        if (*flags & 0x10) {
            *(s16 *)(p + 0xB42) = 1;
        } else {
            *(s16 *)(p + 0xB42) = 0;
        }
        if (*flags & 0x20) {
            *(s16 *)(p + 0xB86) = 1;
        } else {
            *(s16 *)(p + 0xB86) = 0;
        }
        if (*flags & 0x40) {
            *(s16 *)(p + 0xBCA) = 1;
        } else {
            *(s16 *)(p + 0xBCA) = 0;
        }
        if (*flags & 0x80) {
            *(s16 *)(p + 0xC0E) = 1;
        } else {
            *(s16 *)(p + 0xC0E) = 0;
        }
        if (*flags & 0x100) {
            *(s16 *)(p + 0xC52) = 1;
        } else {
            *(s16 *)(p + 0xC52) = 0;
        }
        if (*flags & 0x8000) {
            *(s16 *)(p + 0xE2E) = 1;
        } else {
            *(s16 *)(p + 0xE2E) = 0;
        }
    }

    val = (*(Type2 **)(arg0 + 0x2F28))->f4->f48;
    if (val != *(s32 *)(arg0 + 0x2318)) {
        *(s32 *)(arg0 + 0x2674) = val;
    }
}
