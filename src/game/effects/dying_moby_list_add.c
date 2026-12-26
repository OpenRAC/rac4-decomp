/* cflags: */
/* C from the PAL source src/pal/game/effects/dying_moby_list_add.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x9B];
    s16 class_id;
} Moby;

typedef void (*Callback)(u8 *);

typedef struct {
    u8 *object;
    u32 color;
    s32 f8;
    f32 fraction;
    Callback callback;
    u8 tail[12];
} Entry;

extern Moby *dying_moby_manager;
extern s32 dying_moby_count;
extern Entry dying_moby_list[];
extern u8 *moby_spawn(s32 classId, s32 flags);
extern void moby_delete(void *);
extern void moby_get_rgb(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

/* Adds an object to the dying list (64 entries) to be faded out; when the list's manager object
   cannot be created or the list is full, hands it to the callback or deletes it at once. */
void dying_moby_list_add(u8 *moby, s32 kind, Callback callback, f32 fade)
{
    Moby *owner = dying_moby_manager;
    u8 *manager_moby;
    s32 r, g, b;
    s32 n;

    if (owner == 0 || owner->class_id != 0xC41 || owner->state == 0xFE || owner->state == 0xFD) {
        manager_moby = moby_spawn(0xC41, 0x80);
        dying_moby_count = 0;
        dying_moby_manager = (Moby *)manager_moby;
        if (manager_moby != 0) {
            manager_moby[0x30] = 0xFF;
        } else if (callback != 0) {
            callback(moby);
        } else {
            moby_delete(moby);
        }
    }
    *(s32 *)(moby + 0x98) = 0;
    *(s32 *)(moby + 0x48) = 0;
    *(u16 *)(moby + 0x34) |= 2;
    if (dying_moby_count < 0x40) {
        moby_get_rgb(moby, &r, &g, &b);
        n = dying_moby_count;
        dying_moby_list[n].object = moby;
        dying_moby_list[n].color = (b << 16) | (g << 8) | r;
        dying_moby_list[n].f8 = kind;
        dying_moby_list[n].fraction = fade;
        dying_moby_list[n].callback = callback;
        dying_moby_count = n + 1;
    } else if (callback != 0) {
        callback(moby);
    } else {
        moby_delete(moby);
    }
}
