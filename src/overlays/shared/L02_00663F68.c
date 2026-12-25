#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[0x10];
    u8 b2C;
    u8 pad2D[3];
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3C;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    u8 b50;
    u8 b51;
} Record;

typedef struct {
    u8 pad0[4];
    Record *(*create)(void *);
} Handler;

extern Handler *func_00488C98(void *);
extern s32 func_L01_00666D98(Record *);
extern void moby_delete(void *);

/* Has the object's handler create its record, clears it, and hands the object to `moby_delete`. */
void func_L02_00663F68(void *object) {
    Record *r = func_00488C98(object)->create(object);

    if (r != 0) {
        r->w18 = 0;
        func_L01_00666D98(r);
        r->b51 = 1;
        r->b2C = 0;
        r->w30 = 0;
        r->w34 = -1;
        r->w48 = -1;
        r->w38 = -1;
        r->w44 = -1;
        r->w3C = -1;
        r->w40 = -1;
        r->b50 = 0;
        r->w4C = -1;
    }
    moby_delete(object);
}
