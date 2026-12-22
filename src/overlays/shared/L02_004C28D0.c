#include "common.h"

typedef struct {
    u8 unk0[0x59E];
    u8 kindState[0x40];
} Globals_0038B640;

extern s32 D_0021E6F4;
extern s8 *D_0021DFF0;
extern Globals_0038B640 D_0038B640;

// Returns 0 only while D_0021E6F4 is 1, the record at +0xAC of the object has
// a kind other than 10 with byte +5 set, the per-kind byte at D_0038B640+0x59E
// is not 1, and both flags (+0x23, +0xA) of the D_0021DFF0 block are clear;
// otherwise returns 1.
s32 func_L02_004C28D0(u8 *object) {
    s32 mode = D_0021E6F4;
    u8 *record = *(u8 **)(object + 0xAC);
    s32 kind;
    s32 result;

    if (mode != 1) {
        return 1;
    }
    kind = *(s32 *)(record + 8);
    if (kind == 10) {
        return 1;
    }
    if (record[5] != 0) {
        if (D_0038B640.kindState[kind] == mode || D_0021DFF0[0x23] != 0 || D_0021DFF0[0xA] != 0) {
            return 1;
        }
        result = 0;
    } else {
        result = 1;
    }
    return result;
}
