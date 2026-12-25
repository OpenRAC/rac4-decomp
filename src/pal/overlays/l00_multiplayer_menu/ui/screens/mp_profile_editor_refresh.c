#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x78 - 0x24];
    s32 (*x78)(VObj *);
    u8 pad7C[0xA8 - 0x7C];
    s32 (*xA8)(VObj *);
    u8 padAC[0xE8 - 0xAC];
    void (*xE8)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    u8 padB4[0xC8 - 0xB4];
    VObj *xC8;
    VObj *xCC;
    u8 padD0[0xD8 - 0xD0];
    VObj *xD8;
    u8 padDC[0xEC - 0xDC];
    VObj *xEC;
    u8 padF0[0xF4 - 0xF0];
    VObj *xF4;
    u8 padF8[0x260 - 0xF8];
    s32 x260;
} Obj;

typedef struct {
    u8 pad0[0x162];
    s16 x162;
    u8 pad164[0x1E0 - 0x164];
} Entry;

s32 mp_edited_profile_index = 0;
s32 mp_preview_skin = 0;
extern s32 D_00171DC4[];
extern s32 D_001719D0[];
extern Entry mp_profile_records[];
extern Entry mp_profiles[];
extern char D_00221660[];

extern s32 func_0011A2DC(void *, void *, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_0045E850(s32);
extern void func_L00_0071BC38(s32, s32);
extern void mp_profile_editor_sync_fields(Obj *, s32);

#define PR(k) { char *f = D_00221660; func_0011D920(buf, f, func_0045E850(k)); p->x260 = 1; }

void mp_profile_editor_refresh(Obj *p) {
    char buf[32];
    s32 old_skin;
    s32 skin;
    s32 s;
    s32 id;
    Entry *profile;
    char *fmt;

    old_skin = mp_preview_skin;
    skin = p->xD8->x58->xA8(p->xD8);
    mp_preview_skin = skin;
    if (old_skin != skin) {
        func_L00_0071BC38(skin, 0);
    }
    mp_profile_editor_sync_fields(p, 1);
    profile = &mp_profile_records[mp_edited_profile_index];
    D_00171DC4[0] = profile->x162;
    if (func_0011A2DC(profile, &mp_profiles[mp_edited_profile_index], 0x1E0) != 0) {
        PR(0x1256);
    } else {
        PR(0x100);
    }
    s = func_0045E850(0x1CAB);
    if (D_001719D0[0] != 2) {
        p->xEC->x58->xE8(p->xEC, s);
        p->xEC->x58->x20(p->xEC, 3, 0);
    } else {
        p->xEC->x58->xE8(p->xEC, s);
        p->xEC->x58->x20(p->xEC, 2, 0);
    }
    p->xF4->x58->xE8(p->xF4, func_0045E850(0x100));
    p->xB0->x58->x20(p->xB0, 4, 0);
    if (p->xC8->x58->x78(p->xC8) != 0) {
        p->xCC->x58->x20(p->xCC, 4, 0);
    } else {
        p->xCC->x58->x20(p->xCC, 3, 0);
    }
}
