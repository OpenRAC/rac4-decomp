#include "vu0.h"
#include "pal/message_00420E50.h"
extern s32 func_0054A7E0(u8 *, s32);
extern s32 func_00511298(void *);
extern s32 D_00220B98;

typedef struct {
    vu0_q position, f10, direction, f30;
    u8 *player;
    void *target;
} Info;

/* Fill the type-8 message with the direction, target and adjusted position. */
void func_00420D00(u8 *obj, Message *out)
{
    if (out->type == 8) {
        Info *info = *(Info **)(obj + 0xAC);

        u8 *player = info->player;
        vec_unpack(out->direction, info->direction);
        out->value += func_0054A7E0(*(u8 **)(player + 0x26E4), 7) * 10;
        if (info->target) {
            out->id = func_00511298(info->target);
        } else {
            if (info->player && *(s16 *)(info->player + 0x2F8))
                out->flags |= 0x80;
            out->id = D_00220B98;
        }
        vec_unpack(out->position, info->position);
        out->position[2] -= 0.2f;
    }
}
