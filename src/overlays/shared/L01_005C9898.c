/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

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
} Sprite;
extern Sprite *func_00490968(s32);
extern Sprite *func_L00_005E4298(s32);
extern u8 *D_00298958[];

/* Allocate a local sprite and initialize its placement and visual properties. */
Sprite *func_L01_005C9898(const vu0_q *origin,u32 colour,u8 opacity,s32 texture,s32 style,s32 resource,s32 attachMode,Parent *parent,f32 size)
{
    Sprite *sprite;
    if (resource != -1) sprite = func_00490968(0x3B);
    else sprite = func_L00_005E4298(0x3B);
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
        {u8 entry=D_00298958[texture][0];
         sprite->resource=(s16)resource;
         sprite->texture=entry;}
    }
    return sprite;
}
