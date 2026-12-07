/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 f0;
    void **f4;
    s32 f8;
    s32 fC;
} Type1;

extern void *func_L00_004FB200(void *buffer, u32 newSize, u32 oldSize);

/* Inserts a word into a growable word list at an index (appends when the index is out of range). */
s32 func_L00_0052B1F0(Type1 *list, void *value, s32 index) {
    s32 i;

    if (list->f0 + 1 >= list->fC) {
        void **buf = func_L00_004FB200(list->f4, list->fC * 8, list->fC * 4);
        if (buf == 0) {
            return 0;
        }
        list->f4 = buf;
        list->fC = list->fC * 2;
    }
    if (index >= list->f0 || index < 0) {
        list->f4[list->f0] = value;
    } else {
        void **data = list->f4;
        void **prev = data - 1;
        for (i = list->f0; i > index; i--) {
            data[i] = prev[i];
        }
        list->f4[index] = value;
    }
    list->f8 = 0;
    list->f0++;
    return list->f0;
}
