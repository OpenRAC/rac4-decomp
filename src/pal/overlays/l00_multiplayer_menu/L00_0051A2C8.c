/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"

typedef struct MenuBufferOwner MenuBufferOwner;

typedef struct {
    u8 pad[0x18];
    void (*release)(MenuBufferOwner *);
} MenuBufferMethods;

struct MenuBufferOwner {
    MenuBufferMethods *methods;
    u8 pad[0x70];
    u32 size;
    void *buffer;
};

extern void *func_0011A518(void *out, s32 value, u32 size);

void func_L00_0051A2C8(u8 *obj) {
    s32 end = (s32)(obj + 0x108);
    void **item = (void **)(obj + 0x88);
    s32 flag = (s32)(obj + 0xC8);

    do {
        void *entry = *item;

        if (entry != NULL && (*(s32 *)flag & 1) != 0) {
            func_L00_004FB228(entry);
            *item = NULL;
        }
        *(s32 *)flag = 0;
        flag += 4;
        item++;
    } while (flag < end);

    func_L00_004FB228(obj);
}

void func_L00_0051AB68(MenuBufferOwner *obj) {
    MenuBufferMethods *methods = obj->methods;
    void *buffer;

    if (methods != NULL && methods->release != NULL) {
        methods->release(obj);
    }
    buffer = obj->buffer;
    if (buffer != NULL) {
        func_0011A518(buffer, 0, obj->size);
        func_L00_004FB228(obj->buffer);
        obj->buffer = NULL;
        obj->size = 0;
    }
    func_0011A518(obj, 0, 0x90);
}

void func_L00_0051AB28(MenuBufferOwner *owner)
{
    func_L00_0051AB68(owner);
    if (owner->buffer != NULL) {
        func_L00_004FB228(owner->buffer);
    }
    func_L00_004FB228(owner);
}
