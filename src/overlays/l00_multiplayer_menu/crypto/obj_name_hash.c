/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { s32 count; s32 (**f4)(s32); } NameTypeList;
extern NameTypeList *obj_name_hash_funcs[];
extern s32 lh_string_hash(s32);

/* Hashes a name record with the type's hash function or the default string hash, then XORs in
   the type. */
s32 obj_name_hash(s32 *record) {
    NameTypeList *funcs = obj_name_hash_funcs[0];
    s32 hash;
    if (funcs != 0 && funcs->count > record[0]) {
        hash = funcs->f4[record[0]](record[2]);
    } else {
        hash = lh_string_hash(record[2]);
    }
    return hash ^ record[0];
}
