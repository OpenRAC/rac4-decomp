#include "common.h"
#include "names/core.h"

extern char *libc_strcpy(char *, char *);

extern s32 D_222064;
extern s32 D_222068;
extern s32 D_22206C;
extern s32 D_222070;
extern char D_355220[];
extern char D_3552A0[];

/* Puts a text in one of two message slots with a duration and a player value, using the second
   when the first is busy and dropping it when both are. */
void func_00547B08(char *text, s32 player, s32 duration) {
    s32 *timer;
    s32 *owner;
    char *message;

    if (text != 0) {
        if (duration > 0 && player >= 0) {
            timer = &D_222064;
            owner = &D_22206C;
            message = D_355220;
            if (D_222064 > 0 && D_222068 > 0) {
                return;
            }
            if (*timer > 0) {
                timer = &D_222068;
                owner = &D_222070;
                message = D_3552A0;
            }
            *timer = duration;
            *owner = player;
            libc_strcpy(message, text);
        }
    }
}
