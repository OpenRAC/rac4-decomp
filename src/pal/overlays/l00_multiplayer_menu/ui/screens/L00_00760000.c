#include "common.h"
#include "names/pal/core.h"

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0x20];
    void (*f20)(Item *, s32, s32);
    void (*f24)(Item *, s32, s32);
    void (*f28)(Item *, s32);
    u8 _p2C[0x54 - 0x2C];
    void (*f54)(Item *, s32);
    u8 _p58[0x60 - 0x58];
    void (*f60)(Item *, s32, s32);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0x18C];
    Item *x18C;
    u8 _p190[0x260 - 0x190];
    u8 x260;
    u8 _p261[0x29C - 0x261];
    s32 x29C;
} Self;

typedef struct Prof {
    u8 _p0[0x10];
    s32 x10;
    u8 _p14[0x250 - 0x14];
    u8 x250;
} Prof;

extern u8 *D_L00_0021E070;
extern s32 D_001723F8[];
extern Prof D_001721E0;

extern s32 func_0045E850(s32 id);
extern s32 libc_sprintf(char *, char *, ...);
extern void func_L00_007697C0(s32 id);
extern s32 func_L00_0075C558(Self *);

/* Updates the lobby status button: a countdown in seconds once the first slot state reaches 7,
   otherwise the host's start button or the guest's waiting text. Hides it when there is no
   roster. */
void func_L00_00760000(Self *page)
{
    u8 *roster;
    char buf[0x40];
    s32 seconds_left;
    s32 local_slot;
    s32 i;
    s32 id;

    roster = D_L00_0021E070;
    if (roster == 0) {
        goto none;
    }
    if (roster[0x10E] >= 7) {
        seconds_left = (*(s32 *)(roster + 0x1A0) - D_001723F8[0]) / 1000 + 1;
        libc_sprintf(buf, (char *)func_0045E850(0x1876), seconds_left);
        if (page->x29C != seconds_left) {
            func_L00_007697C0(0x8F);
        }
        page->x29C = seconds_left;
        page->x18C->vt->f20(page->x18C, 2, 0);
        page->x18C->vt->f54(page->x18C, 0);
        page->x18C->vt->f60(page->x18C, 0x40, 1);
        page->x18C->vt->f28(page->x18C, (s32)buf);
        return;
    }
    if (D_001721E0.x250 != 0) {
        if (page->x260 != 0 && func_L00_0075C558(page) != 0) {
            page->x18C->vt->f24(page->x18C, 2, 0);
            page->x18C->vt->f60(page->x18C, 0x40, 1);
        } else {
            page->x18C->vt->f24(page->x18C, 3, 0);
            page->x18C->vt->f60(page->x18C, 0x40, 0);
        }
        page->x18C->vt->f28(page->x18C, func_0045E850(0x2EAA));
    } else {
        local_slot = -1;
        for (i = 0; i < 10; i++) {
            if ((roster + i)[0x104] == D_001721E0.x10) {
                local_slot = i;
                break;
            }
        }
        if (local_slot >= 0 && (roster + local_slot)[0x10E] == 6) {
            page->x18C->vt->f28(page->x18C, func_0045E850(0x16D9));
        } else {
            page->x18C->vt->f28(page->x18C, func_0045E850(0x1102));
        }
    }
    return;
none:
    page->x18C->vt->f20(page->x18C, 1, 0);
}
