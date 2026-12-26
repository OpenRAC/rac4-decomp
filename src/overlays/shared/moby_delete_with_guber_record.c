#include "common.h"
#include "names/game.h"
#include "names/levels.h"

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
} GuberRecord;

typedef struct {
    u8 pad0[4];
    GuberRecord *(*create)(void *);
} Handler;

extern Handler *moby_get_class_table(void *);
extern s32 guber_node_free(GuberRecord *);
extern void moby_delete(void *);

/* Has the object's handler create its record, clears it, and hands the object to `moby_delete`. */
void moby_delete_with_guber_record(void *object) {
    GuberRecord *r = moby_get_class_table(object)->create(object);

    if (r != 0) {
        r->w18 = 0;
        guber_node_free(r);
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
