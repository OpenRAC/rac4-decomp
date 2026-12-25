#include "common.h"

extern s32 D_00221858;
extern void func_L00_00775680(u8 *arg0, u8 *arg1);
extern void *func_L00_007756B0(void *arg0, u32 arg1);

typedef struct Type1 {
    s32 f0;
    s32 f4;
    void *f8;
    u32 fC;
} Type1;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Type2;

typedef struct Type3 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    void *f20;
    u32 f24;
    u32 f28;
} Type3;

/* Completion callback for loading an index: if its version matches, rebuilds the entry pool from
   it, freeing entries without flags 0x140, and sets the next command state (4, 1 or 3). */
void func_L00_00775CF0(s32 a0, s32 a1, s32 status, Type3 *command) {
    Type2 *pool;
    Type2 *entry;
    u32 used_count;
    u32 i;
    s32 index;
    s32 s5;
    s32 flags;

    if (status == 0) {
        pool = (Type2 *)command->f20;
        if (pool->f0 == D_00221858) {
            used_count = pool->f8;
            i = 0;
            s5 = used_count;
            pool->fC = used_count;
            if (i < used_count) {
                index = used_count - 1;
                do {
                    entry = (Type2 *)func_L00_007756B0(command->f20, index);
                    entry->f20 = s5;
                    flags = entry->f0 & 0x140;
                    entry->f18 = 0;
                    entry->f0 = flags;
                    if (flags == 0) {
                        func_L00_00775680((u8 *)command->f20, (u8 *)entry);
                        entry->f0 = 0;
                    } else if (i < used_count) {
                        used_count = i;
                    }
                    i += 1;
                    index -= 1;
                } while (i < s5);
            }
            command->f28 = used_count;
            command->f1C = 4;
            command->f18 = command->f14 ^ 1;
        } else {
            command->f1C = 1;
            command->f18 = command->f14;
        }
    } else {
        command->f1C = 3;
    }
    command->f24 = 0xFFFFFFFFU;
}
