/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {u8 pad0[0x10];vu0_q position;} Parent;
typedef struct { vu0_q offset; s32 mode; Parent *parent; } Attach;
typedef struct {
    u8 f0,f1,texture,style;
    u32 colour;
    u8 opacity,kind;
    s16 resource;
    f32 size;
    vu0_q position;
    Attach attach;
} AttachedSprite;
extern AttachedSprite *particle_alloc(s32);
extern AttachedSprite *func_L00_00508570(s32);
extern u8 *particle_texture_table[];

/* Allocate a local sprite and initialize its placement and visual properties. */
AttachedSprite *particle_spawn_attached_sprite(const vu0_q *origin,u32 colour,u8 opacity,s32 texture,s32 style,s32 resource,s32 attachMode,Parent *parent,f32 size)
{
    AttachedSprite *sprite;
    if (resource != -1) sprite = particle_alloc(0x3B);
    else sprite = func_L00_00508570(0x3B);
    if (sprite) {
        Attach *anchor=&sprite->attach;
        anchor->mode=attachMode;
        anchor->parent=parent;
        if (attachMode==1 && parent) {
            anchor->offset=vu0_sub_xyz(*origin,parent->position);
        }
        sprite->position=*origin;
        sprite->colour=colour;
        sprite->kind=0x21;
        sprite->style=style ? 0x44 : 0x48;
        sprite->opacity=opacity;
        sprite->f1=0;
        sprite->size=size*210000.0f;
        {u8 entry=particle_texture_table[texture][0];
         sprite->resource=(s16)resource;
         sprite->texture=entry;}
    }
    return sprite;
}
