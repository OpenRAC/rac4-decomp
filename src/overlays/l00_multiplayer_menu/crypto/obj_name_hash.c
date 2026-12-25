/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { s32 f0; s32 (**f4)(s32); } Type1;
extern Type1 *obj_name_hash_funcs[];
extern s32 func_L00_004F9080(s32);

/* Hashes a name record with the type's hash function or the default string hash, then XORs in
   the type. */
s32 obj_name_hash(s32 *record) {
    Type1 *funcs = obj_name_hash_funcs[0];
    s32 hash;
    if (funcs != 0 && funcs->f0 > record[0]) {
        hash = funcs->f4[record[0]](record[2]);
    } else {
        hash = func_L00_004F9080(record[2]);
    }
    return hash ^ record[0];
}
