#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    char f10[0x40];
    u8 f50;
    u8 f51;
} Message;

typedef struct {
    s32 count;
    s32 items[5];
} List;

typedef struct {
    s32 f0;
    s32 f4;
} Entry;

typedef struct {
    u8 pad0[0xA8];
    s32 fA8;
} Heap;

extern s32 level_change_get_to(void);
extern void func_004F5420(s32);
extern s32 func_0054AAD8(s32);
extern Entry *func_0054A980(s32);
extern char *libc_strncpy(char *, const char *, u32);
extern char *text_get(s32);
extern void func_004F2728(s32, s32);
extern void func_004F3220(s32, List *);
extern void func_004F4E00(s32, s32 *, s32);
extern void func_004F3390(s32, s32 *, s32);
extern s32 func_004F4E88(void);
extern void func_004F4F70(s32);
extern void func_004F5530(void (*)(void));
extern void func_004F5868(void);
extern void func_004F5AA8(void);

u8 D_002209B4 = 0;
extern s32 split_screen_mode;
extern s32 D_00221F44;
extern s16 D_001DFC4A[];
extern Message D_003289E8;
extern u8 D_003DB7E0[];
extern List D_003DBFC0;
extern List D_003DBFD8;
extern Heap D_0023AB00;
extern vu0_q D_0023F800[4];

/* Open the message screen: take its text, send the item lists, reserve its memory and set the corners it is drawn with. */
s32 func_004F5890(void)
{
    s32 size;
    s32 id;
    s32 base;
    Entry *entry;
    vu0_q *corners;
    vu0_q low, wide, tall, tail, left;

    split_screen_mode = 0;
    D_003289E8.f50 = 0;
    D_003289E8.f51 = 0;
    id = level_change_get_to();
    func_004F5420(1);
    entry = func_0054A980(func_0054AAD8(id));
    if (D_002209B4) {
        if (D_003DB7E0[0])
            libc_strncpy(D_003289E8.f10, (char *)D_003DB7E0, 0x40);
    } else {
        libc_strncpy(D_003289E8.f10, text_get(entry->f4), 0x40);
    }
    func_004F2728(1, 0);
    func_004F3220(5, &D_003DBFC0);
    if (D_002209B4)
        func_004F4E00(4, D_003DBFD8.items, D_003DBFD8.count);
    else
        func_004F4E00(4, D_003DBFC0.items, D_003DBFC0.count);
    base = D_0023AB00.fA8;
    func_004F3390(id, &size, base);
    D_003289E8.f0 = base;
    base += size;
    D_0023AB00.fA8 = base;
    D_00221F44 = 0x2A2828;
    corners = D_0023F800;
    low = vu0_pair_const_q(0xBF000000, 0);
    wide = vu0_pair_const_q(0x3F19999A, 0x3F19999A);
    tall = vu0_pair_const_q(0x3F4CCCCD, 0x3F4CCCCD);
    tail = vu0_pair_const_q(0x3F4CCCCD, 0xBECCCCCD);
    left = vu0_pair_const_q(0xBF19999A, 0xBF19999A);
    corners[0] = pcpyld_asm(tail, tall);
    corners[1] = pcpyld_asm(low, left);
    corners[2] = pcpyld_asm(vu0_pair_const_q(0x3F19999A, 0xBECCCCCD), wide);
    corners[3] = pcpyld_asm(low, wide);
    func_004F4F70(func_004F4E88());
    func_004F5530(func_004F5AA8);
    func_004F5868();
    D_001DFC4A[0] = 1;
    return 1;
}
