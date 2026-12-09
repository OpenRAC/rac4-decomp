/* COMPILE failed.
 * The assembler padding pass rejects the branch in a wait loop; the C records the channel and request setup.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00157D60 nonmatching/core/func_00157D60.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[0x24];
    s32 ready;
} Channel;

typedef struct {
    s32 f0;
    u8 pad[0xC];
    s32 f10;
} Request;

extern void func_00129D90(s32);
extern s32 func_0012A538(Channel *, s32, s32);
extern s32 func_0011D5D8(const char *, ...);
extern s32 func_00158A30(s32, s32, void *);
extern char D_001A4720[], D_001A4748[];
extern Channel D_1BD480[], D_1C1FC0[];
extern Request D_001C1F80[];
extern s32 D_001BD700[], D_001BE700[];
extern u8 D_001BF700[], D_001C0700[], D_001C1700[], D_001C1B40[];
extern u64 D_0021DD00[];
extern s32 D_0021D9C0[], D_0021DCCC[], D_0021DCDC[], D_0021DCE4[], D_0021DCD4[];
s32 *D_0021DCC8 = 0;
u8 *D_0021DCE0 = 0;
u8 *D_0021DCD8 = 0;
s32 D_0021DD20 = 0;
s32 D_0021DCF0 = 0;
s32 D_0021DCF8 = 0;
s32 D_0021DCD0 = 0;

void func_00157D60(s32 flags)
{
    struct {
        Request *request;
        s32 flags;
    } msg;
    s32 retries;

    D_0021DCC8 = D_001BD700;
    D_0021DCCC[0] = (s32)D_001BE700;
    D_0021DCE0 = D_001C1700;
    D_0021DCE4[0] = (s32)D_001C1B40;
    D_0021DCD8 = D_001BF700;
    D_0021DCDC[0] = (s32)D_001C0700;
    if (flags & 2)
        D_0021DD20 = 1;
    else
        D_0021DD20 = 0;

    func_00129D90(0);
    do {
        if (func_0012A538(D_1BD480, 0x123456, 0) < 0) {
            func_0011D5D8(D_001A4720, D_001A4748, 0xB5);
            for (;;) {}
        }
        for (retries = 9999; retries >= 0; --retries) {}
    } while (!D_1BD480->ready);

    D_0021DCF0 = 0;
    D_0021DCF8 = 0;
    D_0021DD00[0] = 0;
    D_0021D9C0[0] = 0;
    do {
        if (func_0012A538(D_1C1FC0, 0x123457, 0) < 0) {
            func_0011D5D8(D_001A4720, D_001A4748, 0xCA);
            for (;;) {}
        }
        for (retries = 9999; retries >= 0; --retries) {}
    } while (!D_1C1FC0->ready);

    D_001BE700[0] = 0;
    D_001C1F80[0].f0 = 0;
    D_001BD700[0] = 0;
    D_0021DCD4[0] = 0xFFC;
    msg.request = D_001C1F80;
    msg.flags = flags;
    D_001C1F80[0].f10 = 0;
    D_0021DCD0 = 0xFFC;
    func_00158A30(0, 8, &msg);
}
