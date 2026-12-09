/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01F0414C(s32 *arg0, s32 arg1);
extern void func_01F041A0(void *entry, char *key, char *value);
extern void func_01F0C090(char *arg0, s32 arg1);

extern s32 D_0019E050[];

typedef struct {
    s32 f0;
    s32 f4;
} Type2;

typedef struct {
    Type2 f0[0x40];
    s32 f200;
} Type1;

/* Inserts a key/value entry into table arg0 if not already present and under capacity 0x40. */
void func_01F0435C(Type1 *arg0, char *arg1, char *arg2) {
    s32 i;

    if (arg1 == NULL || arg2 == NULL) {
        func_01F0C090((char *)D_0019E050, 0x5A);
    }
    for (i = 0; i < arg0->f200; i++) {
        if (func_01F0414C((s32 *)&arg0->f0[i], (s32)arg1) != 0) {
            return;
        }
    }
    if (arg0->f200 < 0x40) {
        func_01F041A0(&arg0->f0[arg0->f200], arg1, arg2);
        arg0->f200++;
    } else {
        func_01F0C090((char *)D_0019E050, 0x75);
    }
}
