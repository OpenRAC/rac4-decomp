/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x8]; s32 f8; s32 fC; } Ent;
typedef struct { char _p0[0x460]; s32 f460; } Grp;
typedef struct {
    char _p0[0x100];
    s32 f100;
    char _p1[0x34];
    Grp *f138;
    char _p2[0x40];
    s32 *f17C;
} Ctx;

extern Grp *func_01EC8EA8(Grp *, s32);
extern Ctx *D_00167F38;

s32 func_01ECF028(u32 arg0) {
    Grp *g;
    s32 i;
    s32 j;
    s32 ok;

    if (arg0 >= (u32)D_00167F38->f100) {
        return -1;
    }
    g = D_00167F38->f138;
    if (g == NULL) {
        return -1;
    }
    if (D_00167F38->f100 == (s32)arg0) {
        return -1;
    }
    i = 0;
    do {
        ok = 1;
        for (j = 0; j < g->f460; j++) {
            Ent *e = func_01EC8EA8(g, j);
            if (e != NULL && i >= e->f8 && i < e->f8 + e->fC) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            if (D_00167F38->f17C[i] == 0) {
                for (j = i + 1; j < i + (s32)arg0; j++) {
                    if (D_00167F38->f17C[j] != 0) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    return i;
                }
            }
        }
        i++;
    } while (i < D_00167F38->f100 - arg0);
    return -1;
}
