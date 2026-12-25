#include "common.h"
#include "names/game.h"

/* Releases the oldest frame of the video output ring by lowering its count, never below zero. */
void vo_buf_dec_count(volatile s32 *vo_buf) {
    if (vo_buf[3] > 0) {
        vo_buf[3] = vo_buf[3] - 1;
    }
}
