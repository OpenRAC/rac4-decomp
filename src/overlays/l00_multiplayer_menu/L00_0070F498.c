#include "common.h"

#include "pal/l00_menu_queue.h"
#include "pal/request_761c88.h"
extern MenuQueueNode *D_00220A18;

typedef struct PalPlayerSlot {
    s32 id;
    u8 sign;
    s32 team;
    u8 padC[0x18];
    s32 f24;
    u8 pad28[0x4];
} PalPlayerSlot;

extern s32 func_0011D9A8(void *p, const char *fmt, ...);
extern s32 func_0012E370(void);
extern s64 func_0012FEB0(s64, s64);
extern void func_L00_007106C0(void);
extern void func_L00_0070F9E0(void);
extern void func_L00_0070D1A0(void);
extern void func_L00_0070F798(s32 id, s32 full);
extern PalPlayerSlot D_003B1738[];
extern char D_00220B60[];
extern char D_00220B30[];
/* Keep the retail gp-relative loads. The strong definitions are in L00_007130A8.c. */
s32 D_00220B0C __attribute__((weak)) = 0;
s32 D_00220B18 __attribute__((weak)) = 0;

/* Parses a player-slot update from the request text when status is 2, else looks the request up in the queue. */
s32 func_L00_0070F498(s32 status, PalRequest761C88 *req)
{
    s32 ids[5];
    u8 signs[5];
    s32 teams[5];
    s32 value;
    s32 ok;
    s32 i;
    s32 j;
    s32 changed;
    s32 full;
    u8 *p;
    s32 ret = 1;
    PalRequest761C88 *r;

    if (~D_003B1738[0].id == 0) {
        return 2;
    }
    func_L00_007106C0();
    if (status == 2) {
        ok = 1;
        p = (u8 *)req->text_1b;
        if ((*p == 'R' && D_00220B18 != 1) || (*p == 'G' && D_00220B18 != 2)) {
            func_L00_0070F9E0();
        }
        p += 2;
        if (func_0011D9A8(p, D_00220B60, &value) != 1 || value != D_00220B0C) {
            ok = 0;
        }
        if (ok) {
            p += 9;
            for (i = 0; ok && i < 5; i++) {
                if (*p == '-') {
                    signs[i] = 0;
                } else if (*p == '+') {
                    signs[i] = 1;
                } else {
                    ok = 0;
                }
                if (ok) {
                    p++;
                    if (*p == '1') {
                        teams[i] = 1;
                    } else if (*p == '2') {
                        teams[i] = 2;
                    } else {
                        ok = 0;
                    }
                    if (ok) {
                        p++;
                        if (func_0011D9A8(p, D_00220B30, &ids[i]) != 1) {
                            ok = 0;
                        } else {
                            p += 8;
                        }
                    }
                }
            }
        }
        full = 0;
        if (ok && D_003B1738[0].id == ids[0]) {
            changed = 0;
            for (j = 0; j < 5; j++) {
                if (D_003B1738[j].id != ids[j]) {
                    changed = 1;
                }
                D_003B1738[j].id = ids[j];
                D_003B1738[j].sign = signs[j];
                D_003B1738[j].team = teams[j];
            }
            if (changed) {
                func_L00_0070D1A0();
            }
            D_003B1738[0].f24 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
            full = 1;
        }
        func_L00_0070F798(req->word_08, full);
        ret = 2;
    } else {
        D_003B1738[0].f24 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
        for (r = (PalRequest761C88 *)D_00220A18; r != NULL; r = r->next_19c) {
            if (r->word_00 == req->word_00 && r->word_08 == req->word_08) {
                ret = 2;
                break;
            }
        }
    }
    return ret;
}
