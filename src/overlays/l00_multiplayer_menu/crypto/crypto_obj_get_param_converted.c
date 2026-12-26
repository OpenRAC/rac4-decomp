/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_005331D0 (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/l00_hash_table.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char D_004A2FC0[];
extern char crypto_bytes_param_methods[];
extern char des_key_info_type[];
extern s32 alg_fetch_or_make_entry(void *, PalMethodBuffer *, const char *);
extern s32 func_L00_00544430(void *);
extern void func_L00_005337F8(void *, s32, u32);
extern void lib_free(void *);



/* Fetches or makes the entry for the DES key info type in `context` and, when that works, returns
   the key parity check of its data. */
s32 crypto_obj_get_param_converted(PalMethodBuffer *entry, void *context)
{
    s32 result = alg_fetch_or_make_entry(context, entry, des_key_info_type);
    if (result == 0) {
        return func_L00_00544430(entry->data);
    }
    return result;
}


extern s32 func_L00_00533318(void *object);
extern s32 alg_call_init_if_unset(void *object, void *descriptor, s32 kind);


typedef struct PalRecordObject PalRecordObject;
struct PalRecordObject {
    u8 pad00[0x14];
    u8 f14[0x14];
    const char *f28;
    PalRecordObject *f2C;
};

extern void *lib_malloc(u32 size);
extern void entry_list_init(PalRecordObject *object);
extern void crypto_handle_reset_sub(void *record);
extern const char crypto_obj_type_tag[];
