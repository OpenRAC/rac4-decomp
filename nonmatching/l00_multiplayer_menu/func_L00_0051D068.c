/* cflags: @ee29 -O2 -G0 */
/*
 * Native US check: MATCH for the 156-byte body. Held from src/ because
 * the legacy inventory currently gives the function a 56-byte extent.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0051D068 nonmatching/l00_multiplayer_menu/func_L00_0051D068.c --diff
 */
#include "common.h"

typedef struct {
    s32 type;
    u8 pad4[8];
    void *payload;
} Type1;

extern void func_L00_00526210(void *);
extern void func_L00_00519888(void *);
extern void func_L00_00519050(void *);

/* Dispatch payload cleanup by type. */
void func_L00_0051D068(Type1 *record) {
    switch (record->type) {
    case 6:
    case 0x13:
        func_L00_00526210(record->payload);
        break;
    case 0x42:
    case 0x46:
    case 0x71:
    case 0x74:
        func_L00_00519888(record->payload);
        break;
    case 0x1C:
        func_L00_00519050(record->payload);
        break;
    }
}

