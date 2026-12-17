#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    void *value;
} Data;

typedef struct {
    u8 pad00[0x20];
    u8 type;
    u8 pad21[3];
    Data *data;
    u8 pad28[0x70];
    void *value;
} Moby;

typedef struct {
    u8 pad00[0xF0];
    s32 active;
    Moby *obj;
    u8 padF8[8];
    s32 mode;
} View;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    u8 pad40[0x54];
    s32 index;
} CameraSource;

typedef struct {
    vu0_q position, vectors[4];
    CameraSource *source;
    s32 index;
    u8 pad58[0xF8];
    View view;
    u8 pad254[0x5C];
    s16 mode;
    u8 pad2B2[0xDE];
    vu0_q matrix[3];
    u8 pad3C0[0x60];
    vu0_q clear;
    u8 pad430[0x34];
    s32 count, timer, last;
} Cam;

extern Moby *D_002358D0[];
extern s32 *D_0021DDA4, *D_0021DDA8;
extern vu0_q D_0022AE40[];
extern Cam D_00229C80[];
extern s32 D_0021EDC8;
extern void func_0043D160(s32);
extern void func_0043D250(s32);
extern void func_0043CF48(s32);
extern void func_0043CB90(s32, s32);
extern s32 func_0043AF40(s32);
extern void func_0043B6D0(s32);
extern void func_0043C790(CameraSource *);
extern void func_00476D60(vu0_q *, vu0_q *);
extern void func_0043C838(s32, vu0_q *, s32);
extern void func_0043CF28(s32);
/* PAL passes the current camera at 0x43DCC4. The empty US definition omits the argument. */
extern void func_0043D938(Cam *);
extern void func_0043A1E0(s32);
extern s32 func_004534D0(s32 *);
extern void func_0043D360(s32);

/* Temporarily detach the object fields while updating each active camera, then restore them. */
void func_0043D4C0(void) {
    void *saved[16];
    Moby *m;
    Cam *c;
    View *v;
    CameraSource *src;
    s32 i, j, k;
    for (j = 0; j < 16; j++) {
        m = D_002358D0[j];
        if (m) {
            if (m->type == 254)
                goto detach;
            if (m->type == 253) {
            detach:
                D_002358D0[j] = NULL;
            } else {
                saved[j] = m->value;
                m->value = NULL;
            }
        }
    }

    for (i = 0; i < *D_0021DDA4 + *D_0021DDA8; i++) {
        c = &D_00229C80[i];
        v = &c->view;
        if (!v || !v->active)
            continue;
        if (v->mode == 49 && v->obj)
            v->obj->value = NULL;
        c->count++;
        func_0043D160(i);
        func_0043D250(i);
        func_0043CF48(i);
        func_0043CB90(i, 0);
        func_0043AF40(i);
        src = c->source;
        if (c->timer > 0)
            c->mode = 0;
        if (c->mode == 1 || c->mode == 2)
            func_0043B6D0(c->index);
        if (c->mode == 3)
            func_0043C790(src);
        else {
            c->position = src->position;
            c->matrix[0] = src->basis[0];
            c->matrix[1] = src->basis[1];
            c->matrix[2] = src->basis[2];
        }
        func_00476D60(c->matrix, c->vectors);
        func_0043C838(i, c->vectors + 1, 0);
        func_0043C838(i, c->vectors + 2, 1);
        func_0043C838(i, c->vectors + 3, 2);
        func_0043CF28(i);
        func_0043D938(c);
        func_0043A1E0(i);
        c->clear = 0;
        if (v->mode == 49 && v->obj)
            v->obj->value = v->obj->data->value;
        D_0022AE40[i] = c->position;
        func_004534D0(&c->timer);
    }

    if (!D_0021EDC8)
        func_0043D360(0);
    for (k = 0; k < 16; k++) {
        m = D_002358D0[k];
        if (m)
            m->value = saved[k];
    }
}
