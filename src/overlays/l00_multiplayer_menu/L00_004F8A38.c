/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct Type1 {
    void *f0;
    struct Type1 *f4;
    u64 f8;
} Type1;

typedef struct {
    u8 pad0[0xC];
    u32 fC;
    u8 pad10[0x10];
    u64 f20;
    u8 pad28[8];
    u64 f30;
    u8 pad38[0x30];
    u64 f68;
    u64 f70;
    u8 pad78[0x28];
    u32 fA0;
} Type2;

extern u64 func_0012FEB0(u64, u64);
extern void func_L00_004F8CD8(Type2 *);
extern Type1 **func_L00_004F8F78(Type2 *, s32, u64 *);
extern void *func_L00_004FACD8(s32);

/* Inserts a key or replaces an existing key and returns the previous value. */
void *func_L00_004F8A38(Type2 *table, void *key)
{
    Type1 **link;
    Type1 *node;
    u64 hash;
    void *previous;

    table->fA0 = 0;
    if (func_0012FEB0(table->f30 << 8, table->fC) >= table->f20) {
        func_L00_004F8CD8(table);
    }

    link = func_L00_004F8F78(table, (s32)key, &hash);
    node = *link;
    if (node == NULL) {
        Type1 *newNode = func_L00_004FACD8(sizeof(*newNode));

        if (newNode == NULL) {
            table->fA0++;
            return NULL;
        }
        previous = NULL;
        newNode->f0 = key;
        newNode->f4 = NULL;
        newNode->f8 = hash;
        *link = newNode;
        table->f68++;
        table->f30++;
    } else {
        previous = node->f0;
        node->f0 = key;
        table->f70++;
    }
    return previous;
}
