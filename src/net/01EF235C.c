/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"


typedef struct {
    void *key;
    void *value;
} Pair_1EF235C;

typedef struct {
    Pair_1EF235C pairs[128];
    s32 count;
} Pool_1EF235C;

extern char D_0019C5D8[];
extern s32 func_01EEDFE0(void *);
extern void *func_01EEE13C(void);
extern void func_01F0C090(char *, s32);
extern void *func_01EF04A4(void *, s32, s32, s32, char *);
extern void func_01EEDCD0(void *, void *, s32);

void func_01EF235C(Pool_1EF235C *p, void *key, void *value, void *heap) {
    void *h;
    s32 keyLen = func_01EEDFE0(key);
    s32 valueLen = func_01EEDFE0(value);

    if (heap != 0) {
        h = heap;
    } else {
        h = func_01EEE13C();
    }
    if (p->pairs[p->count].key != 0) {
        func_01F0C090(D_0019C5D8, 0x70);
    }
    if (p->pairs[p->count].value != 0) {
        func_01F0C090(D_0019C5D8, 0x71);
    }
    p->pairs[p->count].key = func_01EF04A4(h, keyLen, 0, 0x74, D_0019C5D8);
    p->pairs[p->count].value = func_01EF04A4(h, valueLen, 0, 0x75, D_0019C5D8);
    func_01EEDCD0(p->pairs[p->count].key, key, keyLen);
    func_01EEDCD0(p->pairs[p->count].value, value, valueLen);
    p->count++;
}
