/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "pal/menu_transfer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/levels.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char D_004A2FC0[];
extern char D_004A2FC8[];
extern char D_004A2FB8[];
extern s32 alg_fetch_or_make_entry(void *, PalMethodBuffer *, const char *);
extern s32 func_L00_00544930(void *);
extern void mem_set_checked_mp_menu(void *, s32, u32);
extern void lib_free(void *);

s32 func_L00_005334F0(PalMethodBuffer *object)
{
    object->data = D_004A2FC0;
    return 1;
}

s32 func_L00_005335C0__pal(PalMethodBuffer *object)
{
    object->data = D_004A2FC8;
    return 1;
}

s32 func_L00_00533570(PalMethodBuffer *object, void *source)
{
    s32 status = alg_fetch_or_make_entry(source, object, D_004A2FB8);
    if (status == 0) {
        return func_L00_00544930(object->data);
    }
    return status;
}

void func_L00_00533720(PalMethodBuffer *object)
{
    if (object->release != NULL) {
        object->release(object->data);
    }
    mem_set_checked_mp_menu(object->data, 0, object->length);
    object->length = 0;
    lib_free(object->data);
}

extern s32 func_L00_00533318(void *object);
extern s32 alg_call_init_if_unset(void *object, void *descriptor, s32 kind);

s32 func_L00_005332A0(void *object, s32 (*read)(void **), s32 kind)
{
    void *descriptor;
    s32 result = func_L00_00533318(object);
    if (result == 0) {
        if (!read(&descriptor)) {
            return 0x205;
        }
        result = alg_call_init_if_unset(object, descriptor, kind);
    }
    return result;
}

extern void *lib_malloc(u32 size);
extern s32 entry_list_init(u8 *object);
extern void crypto_handle_reset_sub(void *record);
extern const char crypto_obj_type_tag[];

/* Allocates a key object, initializes its list and sub-object, stores a marker and a pointer to
   itself. Returns 0, or 0x206 when out of memory. */
s32 func_003FF720__pal(PalRecordObject **result)
{
    PalRecordObject *object = lib_malloc(sizeof(*object));
    *result = object;
    if (object == NULL) {
        return 0x206;
    }
    entry_list_init((u8 *)object);
    crypto_handle_reset_sub(object->f14);
    object->f28 = crypto_obj_type_tag;
    object->f2C = object;
    return 0;
}
