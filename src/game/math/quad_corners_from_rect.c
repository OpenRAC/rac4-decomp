/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/game.h"

/* Writes the four corners of a rectangle, given by two opposite corners, as x, y pairs in the
   order top left, top right, bottom left, bottom right. */
void quad_corners_from_rect(float *corners,float left,float top,float right,float bottom) {
    corners[3]=top;corners[7]=bottom;corners[4]=left;corners[6]=right;corners[0]=left;corners[1]=top;corners[2]=right;corners[5]=bottom;
}
