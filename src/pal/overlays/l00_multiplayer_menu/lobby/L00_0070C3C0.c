/* cflags: -G16 */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    u32 f0, f4;
} NetworkId;

typedef struct __attribute__((packed)) {
    NetworkId id;
} PackedId;

typedef struct {
    PackedId ids[16];
    s32 count;
    s32 status;
} MenuIdList;

extern s32 func_01EA8C08(u8 *, u64);
extern char *libc_strncpy(char *, const char *, u32);
extern char D_L00_002234A8[16];
u8 D_L00_00220A99 = 0;
extern s32 D_L00_00220A9C;

/* Resolve the listed IDs and keep the first name on success. */
void func_L00_0070C3C0(const MenuIdList *list)
{
    s32 status = list->status;
    s32 i;
    u8 name[16];
    PackedId id;

    D_L00_00220A99 = 0;
    D_L00_00220A9C = status;
    if (status == 0) {
        for (i = 0; i < list->count; i++) {
            id = list->ids[i];
            func_01EA8C08(name, ((u64)id.id.f4 << 32) | id.id.f0);
            if (i == 0) {
                libc_strncpy(D_L00_002234A8, (const char *)name, 16);
                D_L00_002234A8[15] = 0;
            }
        }
    }
}
