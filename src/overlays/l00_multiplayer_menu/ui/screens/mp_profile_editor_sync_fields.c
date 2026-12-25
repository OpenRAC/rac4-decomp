#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s32 f4;
} SubEntry8;

typedef struct {
    s32 f0;
    SubEntry8 f4[3];
    u8 f1C;
    char name[0x10];
    char password[0x10];
    u8 f3D;
    u8 pad3E;
    u8 f3F;
    u8 f40;
    u8 pad41[0x11F];
    u8 f160;
    u8 f161;
    s16 f162;
    u8 pad164[0x7C];
} Entry3DB030;

typedef struct {
    u8 pad0[0x74];
    void (*f74)(void *, s32);
    s32 (*f78)(void *);
    u8 pad7C[0x28];
    void (*fA4)(void *, s32);
    s32 (*fA8)(void *);
    u8 padAC[0x24];
    void (*fD0)(void *, s32);
    void (*fD4)(void *, s32);
    s32 (*fD8)(void *);
    u8 padDC[0xC];
    void (*fE8)(void *, char *);
    u8 padEC[0x8];
    char *(*fF4)(void *);
    u8 padF8[0x24];
    s32 (*f11C)(void *, s32);
    f32 (*f120)(void *);
} WidgetVtbl;

typedef struct {
    u8 pad0[0x58];
    WidgetVtbl *vtbl;
} Widget;

typedef struct {
    u8 pad0[0xB0];
    Widget *fB0;
    Widget *fB4;
    Widget *fB8;
    Widget *fBC;
    Widget *fC0;
    Widget *fC4;
    Widget *fC8;
    Widget *fCC;
    Widget *fD0;
    Widget *fD4;
    Widget *fD8;
    Widget *fDC;
    u8 padE0[0x160];
    s32 f240;
    u8 pad244[0x28];
    s32 f26C[5];
} Screen753;

s32 mp_edited_profile_index __attribute__((weak)) = 0;
s32 D_002213C0 __attribute__((weak)) = 0;
extern Entry3DB030 mp_profile_records[];
extern char D_002215A8[];
extern char D_002215B0[];
extern u32 D_004EC530[];
extern s32 D_004EC560[];

extern void *libc_memset(void *, s32, s32);
extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern char *func_0011A5D0(char *, const char *);
extern char *libc_strcpy(char *, const char *);
extern s32 text_fit_length(const char *, s32, const char *, f32);

/* Moves the edited profile's settings between the record and the editor widgets: with save zero
   the record is loaded into the widgets (a long name is cut short with a suffix), otherwise the
   widget values are written back. */
void mp_profile_editor_sync_fields(Screen753 *screen, s32 save) {
    Entry3DB030 *profile = &mp_profile_records[mp_edited_profile_index];

    if (save == 0) {
        char buf[0x50];
        s32 len;
        s32 w;
        f32 scale;
        s32 fit;
        s32 i;

        libc_memset(buf, 0, 0x50);
        len = libc_strlen(profile->name);
        w = screen->fB0->vtbl->f11C(screen->fB0, screen->f240);
        scale = screen->fB0->vtbl->f120(screen->fB0);
        fit = text_fit_length(profile->name, (s32)((f32)w * 0.6f), D_002215A8, scale);
        libc_strncpy(buf, profile->name, fit);
        if (fit < len) {
            func_0011A5D0(buf, D_002215B0);
        }
        screen->fB0->vtbl->fE8(screen->fB0, buf);

        for (i = 0; i < 5; i++) {
            if (profile->f40 & D_004EC530[i]) {
                screen->f26C[i] = -2;
                screen->fD8->vtbl->fD0(screen->fD8, D_004EC560[i]);
            }
        }

        screen->fB4->vtbl->fA4(screen->fB4, profile->f1C);
        screen->fB8->vtbl->fA4(screen->fB8, profile->f4[profile->f1C].f1);
        screen->fBC->vtbl->fA4(screen->fBC, profile->f4[profile->f1C].f0);
        screen->fC0->vtbl->fD4(screen->fC0, profile->f4[profile->f1C].f4);
        screen->fC4->vtbl->f74(screen->fC4, profile->f161 != 0);
        screen->fC8->vtbl->f74(screen->fC8, profile->f40 & 1);
        screen->fCC->vtbl->fE8(screen->fCC, profile->password);
        screen->fD0->vtbl->fA4(screen->fD0, profile->f3D);
        screen->fD4->vtbl->f74(screen->fD4, profile->f3F == 0);
        screen->fD8->vtbl->fA4(screen->fD8, profile->f0);
        screen->fDC->vtbl->fD4(screen->fDC, profile->f162);
        D_002213C0 = profile->f160;
    } else {
        profile->f1C = screen->fB4->vtbl->fA8(screen->fB4);
        profile->f4[profile->f1C].f1 = screen->fB8->vtbl->fA8(screen->fB8) != 0;
        profile->f4[profile->f1C].f0 = screen->fBC->vtbl->fA8(screen->fBC) != 0;
        profile->f4[profile->f1C].f4 = screen->fC0->vtbl->fD8(screen->fC0);
        profile->f161 = screen->fC4->vtbl->f78(screen->fC4);
        if (screen->fC8->vtbl->f78(screen->fC8) != 0) {
            profile->f40 |= 1;
        } else {
            profile->f40 &= ~1;
        }
        libc_strcpy(profile->password, screen->fCC->vtbl->fF4(screen->fCC));
        profile->f3D = screen->fD0->vtbl->fA8(screen->fD0);
        profile->f3F = screen->fD4->vtbl->f78(screen->fD4) ^ 1;
        profile->f0 = screen->fD8->vtbl->fA8(screen->fD8);
        profile->f162 = screen->fDC->vtbl->fD8(screen->fDC);
        profile->f160 = D_002213C0;
    }
}
