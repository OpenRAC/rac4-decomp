/* SIZE ours 160 / disc 176. The slot update and packed eight-byte copy use a different schedule. */
/* cflags: -mno-split-addresses */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_004CB298 nonmatching/game/func_004CB298.c --diff */
#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 f34, f38, f3C, f40;
    s64 f44 __attribute__((packed));
    s32 f4C;
} Type1;

typedef struct {
    s32 f0;
    u8 pad4[0x22];
    u8 f26;
} Type2;

extern s32 func_00465C08(void);
extern s32 D_0030E9DC[], D_0021DE10, D_0021DE70, D_0021DD28;
typedef struct {
    s64 data __attribute__((packed));
} Type3;

extern Type3 D_0021DA40[];
extern u8 D_00171948[];
extern Type2 D_00171B40[];

/* Save the current settings to the selected slot when the storage is ready. */
s32 func_004CB298(void)
{
    s32 ready = func_00465C08();
    if (ready == 1) {
        s32 index = D_0030E9DC[0];
        s32 value = D_00171B40->f0;
        Type1 *slot;

        *(s32 *)(D_00171948 + 0x1E4) = ready;
        slot = (Type1 *)(D_00171948 + index * 0x20);
        slot->f38 = value;
        slot->f34 = D_0021DE10;
        slot->f40 = D_0021DE70;
        slot->f3C = D_00171B40->f26;
        slot->f44 = D_0021DA40->data;
        slot->f4C = D_0021DD28;
    }
    return 0;
}
