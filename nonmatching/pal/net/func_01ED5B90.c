/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 43/280 (16 words differ).
 *
 * Handler field loads and stores are scheduled differently, including a split-data low half that shifts by one word.
 * The caller observes the result of the PAL tail transfer through 01ED9420 to 01ED93E8. The earlier mapped C owner declares void, so the source contract must be reconciled before landing.
 * 9/10 checked references match at their offsets; 1 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ED5B90 nonmatching/pal/net/func_01ED5B90.c --diff
 */
#include "common.h"

typedef struct {
    void *f0;
    u8 pad04[0x64];
    void *f68;
    u8 pad6C[0xC];
    void *f78;
    u8 pad7C[0x48];
    void *fC4;
    u8 padC8[0x4C];
    void *f114;
} HandlerTable;

typedef struct {
    void *entries[10];
    s32 mode;
} HandlerConfig;

extern s32 D_00169CD0[];
extern s32 D_00169DD0;
extern s32 D_00169DD4;
extern u8 D_00169D78;
extern u8 D_00169D90;
extern HandlerTable D_001BC8B8;
extern HandlerTable D_001BCAB0;
extern void func_01ED5590(s32);
extern s32 func_01EDDFD8(void);
extern s32 func_01ED9420(void);

/* Initialize the paired network handler tables. */
s32 func_01ED5B90(const HandlerConfig *config, s32 *status)
{
    s32 *active = D_00169CD0;
    s32 result;
    s32 handlers;
    void *first, *third, *fifth, *seventh, *ninth;

    if (*active == 1) {
        *status = -1;
        return -0x13;
    }
    D_00169DD0 = config->mode;
    D_00169DD4 = 0;
    func_01ED5590(0);

    first = config->entries[0];
    D_001BC8B8.f68 = config->entries[1];
    third = config->entries[2];
    D_001BC8B8.f114 = config->entries[3];
    fifth = config->entries[4];
    seventh = config->entries[6];
    ninth = config->entries[8];
    D_001BC8B8.f78 = config->entries[5];
    D_001BCAB0.fC4 = ninth;
    D_001BCAB0.f68 = first;
    D_001BC8B8.f0 = config->entries[7];
    D_001BCAB0.f114 = third;
    D_001BCAB0.f78 = fifth;
    D_001BC8B8.fC4 = config->entries[9];
    D_001BCAB0.f0 = seventh;

    handlers = func_01EDDFD8();
    result = func_01ED9420();
    if (result != 0 || handlers != 0) {
        *status = -1;
        return -1;
    } else {
        *active = 1;
        *status = 0;
        D_00169D78 = 0;
        D_00169D90 = 0;
    }
    return result;
}
