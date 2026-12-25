/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004E0668 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef struct { u8 b[64]; } __attribute__((packed)) S_004DFB88_blk;



typedef struct ObjName {
    s32 type;
    s32 f4;
    const char *name;
} ObjName;
extern s32 obj_name_cleanup_type __attribute__((section(".data")));
extern s32 obj_name_remove(const char *, s32);

/* Removes a name record if the cleanup type filter is negative or matches its type. */
void obj_name_cleanup_entry(void *entry) {
    ObjName *record = entry;
    if (obj_name_cleanup_type < 0 || obj_name_cleanup_type == record->type) {
        obj_name_remove(record->name, record->type);
    }
}
