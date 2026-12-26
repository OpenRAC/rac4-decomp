#include "common.h"
#include "names/game.h"

extern u8 *moby_spawn(s32 classId, s32 flags);
extern void moby_copy_placement(void *arg0, void *arg1);
extern void *moby_get_class_table(s32);
extern void *guber_alloc(s32 arg0, s32 arg1);
extern void moby_set_guber(s32 arg0, void *arg1);

/* Creates the spawned type-7 guber with the given UID: spawns a moby of the class, copies the
   parent's position and angles to it and registers the guber. Returns it, or NULL. */
void *guber_type7_spawn(s32 class_id, s32 flags, s32 uid, s32 parent, s32 spawned) {
    char *guber;
    u8 *moby;
    char *guber_moby;
    void *class_info;

    guber = guber_alloc(uid, -1);
    if (guber != NULL) {
        moby = moby_spawn(class_id, flags);
        *(u8 **)(guber + 0x18) = moby;
        moby_copy_placement(moby, (void *)parent);
        guber_moby = *(char **)(guber + 0x18);
        *(u16 *)(guber + 0x1C) = *(u16 *)(guber_moby + 0x34);
        class_info = moby_get_class_table((s32)guber_moby);
        *(s32 *)(guber + 0x20) = *(s32 *)((char *)class_info + 8);
        moby_set_guber((s32)guber, *(void **)(guber + 0x18));
        *(s8 *)(guber + 0x2C) = (s8)spawned;
    }
    return guber;
}
