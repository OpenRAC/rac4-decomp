#include "common.h"
#include "names/game.h"
/* Pool records occupy 0x20 bytes: 46F948 reads flag+15 and clears0x20. */
typedef struct AnimBlend {
    char pad[0x10];
    struct AnimBlend *next;
    char tail[0xC];
} AnimBlend;
typedef struct {
    char pad[0x24];
    char *table;
    char gap[0x18];
    char *entry;
    f32 position, scale;
    u16 value;
    char gap4E[2];
    AnimBlend *nodes;
    u8 index;
} AnimMoby;
typedef struct {
    char pad[0x2EF0];
    AnimMoby *state;
} Hero;
extern void anim_layer_free(AnimBlend *);
static inline u32 add(u32 offset, u32 base)
{
    return offset + base;
}
/* Snaps the object's animation to a sequence and frame with no blending, releasing all pending
   blend records. */
void hero_snap_anim(Hero *hero, s32 anim_id, s32 frame)
{
    AnimMoby *moby = hero->state;
    AnimBlend *node = moby->nodes;
    while (node) {
        anim_layer_free(node);
        node = node->next;
    }
    moby->index = anim_id;
    moby->nodes = 0;
    {
        char *entry = *(char **)(moby->table + (anim_id << 2) + 0x48);
        moby->position = (f32)frame;
        moby->scale = 1.0f;
        moby->entry = entry;
        moby->value = *(u16 *)((char *)add(frame << 2, (u32)entry) + 0x20);
    }
}
