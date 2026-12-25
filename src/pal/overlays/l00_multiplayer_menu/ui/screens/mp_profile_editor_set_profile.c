/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/menu_handoff.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

s32 mp_edited_profile_index = 0;
s32 D_0022147C = 0;

/* Restores the profile table from its saved copy, then selects which profile the editor works on
   and stores a second flag used by its input handling. */
void mp_profile_editor_set_profile(s32 profile_index, s32 flag) {
    func_L00_007568E8();
    mp_edited_profile_index = profile_index;
    D_0022147C = flag;
}

extern s32 D_001719C8[];
s32 D_L00_00221494 = 0;

s32 func_L00_0069DCD8(s32);

/* When card word +8 is 2, open menu page 7 and invoke the object callback; always publish mode 2. */
void func_L00_00757640(PalMenuHandoffChild *obj) {
    s32 mode;
    s32 page;
    s32 *slot;

    mode = 2;
    if (D_001719C8[2] == mode) {
        func_L00_0069DCD8(0xA);
        func_0047FEB0(0x10, 1, 3, 0, 0);
        page = 7;
        slot = &D_L00_0021DF08;
        *slot = page;
        obj->methods->refresh(obj);
    }
    D_L00_00221494 = mode;
}

extern u8 D_0021F50C;

void func_L00_007568B8(void);
s32 func_L00_007697C0(s32);

/* Mark the selected 0x1E0 record, open menu page 6, play 0x72 and clear the posted mode. */
void func_L00_00757A90(PalMenuHandoffChild *obj) {
    PalMenuHandoffRecord *rec;
    s32 index;
    PalMenuHandoffMethods *methods;
    s32 *slot;

    index = mp_edited_profile_index;
    rec = &mp_profile_records[index];
    rec->fDC = 1;
    if ((rec->f40 & 1) == 0) {
        rec->f2D = 0;
    }
    func_L00_007568B8();
    D_0021F50C = 0;
    func_0047FEB0(0x10, 1, 1, 0, 0);
    slot = &D_L00_0021DF08;
    *slot = 6;
    methods = obj->methods;
    methods->refresh(obj);
    func_L00_007697C0(0x72);
    D_L00_00221494 = 0;
}

extern void func_L00_007575D0(void *);
extern void func_L00_007576B8(void *);
extern s32 func_L00_00757748(void *, s32 *);
extern s32 func_L00_00757B30(void *);
extern void func_L00_0071F8B0(void *, u32);

/* Dispatch the current menu page and update the selected slot. */
s32 func_L00_00757460(u8 *obj, s32 arg1) {
    s32 result;
    s32 slot;
    u8 *entry;
    u8 *inner;

    result = 0;
    switch (D_L00_00221494) {
    case 0:
        func_L00_007575D0(obj);
        break;
    case 1:
        func_L00_00757640((PalMenuHandoffChild *)obj);
        break;
    case 2:
        func_L00_007576B8(obj);
        break;
    case 3:
        result = func_L00_00757748(obj, &arg1);
        break;
    case 6:
        func_L00_00757A90((PalMenuHandoffChild *)obj);
        break;
    case 7:
        result = func_L00_00757B30(obj);
        break;
    }
    slot = *(s32 *)(obj + 0x230);
    if (slot != -1) {
        entry = *(u8 **)(((u32)slot << 2) + obj + 0xB0);
        inner = *(u8 **)(entry + 0x58);
        func_L00_0071F8B0(obj, (*(s32 (**)(u8 *))(inner + 0x44))(entry));
    } else {
        func_L00_0071F8B0(obj, 0xFFFFFFFF);
    }
    return result;
}

typedef struct W W;
typedef struct VT {
    u8 pad0[0x74];
    void (*f74)(W *, s32);
    s32 (*f78)(W *);
    u8 pad7C[0xA4 - 0x7C];
    void (*fA4)(W *, s32);
    s32 (*fA8)(W *);
    u8 padAC[0xD0 - 0xAC];
    void (*fD0)(W *, s32);
    void (*fD4)(W *, s32);
    s32 (*fD8)(W *);
    u8 padDC[0xE8 - 0xDC];
    void (*fE8)(W *, char *);
    u8 padEC[0xF4 - 0xEC];
    char *(*fF4)(W *);
    u8 padF8[0x11C - 0xF8];
    s32 (*f11C)(W *, s32);
    f32 (*f120)(W *);
} VT;
struct W {
    u8 pad0[0x58];
    VT *vt;
};

typedef struct Self {
    u8 pad0[0xB0];
    W *xB0;
    W *xB4;
    W *xB8;
    W *xBC;
    W *xC0;
    W *xC4;
    W *xC8;
    W *xCC;
    W *xD0;
    W *xD4;
    W *xD8;
    W *xDC;
    W *xE0;
    u8 padE4[0x240 - 0xE4];
    s32 x240;
    u8 pad244[0x26C - 0x244];
    s32 x26C[5];
} Self;

typedef struct Team {
    u8 a;
    u8 b;
    u8 pad2[2];
    s32 c;
} Team;

typedef struct Entry {
    s32 x0;
    Team e[3];
    u8 x1C;
    char x1D[0x10];
    char x2D[0x10];
    u8 x3D;
    u8 x3E;
    u8 x3F;
    u8 x40;
    u8 pad41[0x160 - 0x41];
    u8 x160;
    u8 x161;
    s16 x162;
    u8 pad164[0x1E0 - 0x164];
} Entry;

s32 D_00221480[1] = {0};
extern char D_00221668[];
extern char D_00221670[];
extern s32 D_004ECA40[];
extern s32 D_004ECA70[];

extern void libc_memset(void *, s32, s32);
extern s32 libc_strlen(char *);
extern s32 func_L00_00769700(char *, f32, s32, char *);
extern void libc_strncpy(void *, void *, s32);
extern void func_0011A5D0(char *, char *);
extern void libc_strcpy(char *, char *);

#define CALL(o, f) (o)->vt->f(o)
#define CALL1(o, f, a) (o)->vt->f(o, a)

void mp_profile_editor_sync_fields(Self *self, s32 load) {
    Entry *e = (Entry *)&mp_profile_records[mp_edited_profile_index];
    char buf[0x50];
    W *w;
    s32 len;
    s32 v;
    s32 n;
    s32 i;

    if (load == 0) {
        libc_memset(buf, 0, 0x50);
        len = libc_strlen(e->x1D);
        w = self->xB0;
        v = w->vt->f11C(w, self->x240);
        w = self->xB0;
        n = func_L00_00769700(e->x1D, w->vt->f120(w), (s32)(v * 0.6f), D_00221668);
        libc_strncpy(buf, e->x1D, n);
        if (n < len) {
            func_0011A5D0(buf, D_00221670);
        }
        w = self->xB0;
        w->vt->fE8(w, buf);
        for (i = 0; i < 5; i++) {
            if (e->x40 & D_004ECA40[i]) {
                self->x26C[i] = -2;
                w = self->xD8;
                w->vt->fD0(w, D_004ECA70[i]);
            }
        }
        w = self->xB4;
        w->vt->fA4(w, e->x1C);
        w = self->xB8;
        w->vt->fA4(w, e->e[e->x1C].b);
        w = self->xBC;
        w->vt->fA4(w, e->e[e->x1C].a);
        w = self->xC0;
        w->vt->fD4(w, e->e[e->x1C].c);
        w = self->xC4;
        w->vt->f74(w, e->x161 != 0);
        w = self->xC8;
        w->vt->f74(w, e->x40 & 1);
        w = self->xCC;
        w->vt->fE8(w, e->x2D);
        w = self->xD0;
        w->vt->fA4(w, e->x3D);
        w = self->xD4;
        w->vt->f74(w, e->x3F == 0);
        w = self->xD8;
        w->vt->fA4(w, e->x0);
        w = self->xDC;
        w->vt->fD4(w, e->x162);
        D_00221480[0] = e->x160;
        w = self->xE0;
        w->vt->fA4(w, e->x3E);
    } else {
        w = self->xB4;
        e->x1C = w->vt->fA8(w);
        w = self->xB8;
        e->e[e->x1C].b = w->vt->fA8(w) != 0;
        w = self->xBC;
        e->e[e->x1C].a = w->vt->fA8(w) != 0;
        w = self->xC0;
        e->e[e->x1C].c = w->vt->fD8(w);
        w = self->xC4;
        e->x161 = w->vt->f78(w);
        w = self->xC8;
        if (w->vt->f78(w) != 0) {
            e->x40 |= 1;
        } else {
            e->x40 &= ~1;
        }
        w = self->xCC;
        libc_strcpy(e->x2D, w->vt->fF4(w));
        w = self->xD0;
        e->x3D = w->vt->fA8(w);
        w = self->xD4;
        e->x3F = w->vt->f78(w) ^ 1;
        w = self->xD8;
        e->x0 = w->vt->fA8(w);
        w = self->xDC;
        e->x162 = w->vt->fD8(w);
        e->x160 = D_00221480[0];
        w = self->xE0;
        e->x3E = w->vt->fA8(w);
    }
}
