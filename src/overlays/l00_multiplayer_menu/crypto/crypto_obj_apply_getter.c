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
extern s32 func_L00_00544930(void *);
extern void func_L00_005337F8(void *, s32, u32);
extern void lib_free(void *);





extern s32 crypto_obj_validate(void *object);
extern s32 alg_call_init_if_unset(void *object, void *descriptor, s32 kind);

/* Validates the crypto object, gets a method descriptor from `get` (0x205 when it returns 0)
   and calls the init-if-unset routine with `kind`. Returns the first error code, or that
   routine's result. */
s32 crypto_obj_apply_getter(void *object, s32 (*get)(void **), s32 argument)
{
    void *descriptor;
    s32 result = crypto_obj_validate(object);
    if (result == 0) {
        if (!get(&descriptor)) {
            return 0x205;
        }
        result = alg_call_init_if_unset(object, descriptor, argument);
    }
    return result;
}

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
