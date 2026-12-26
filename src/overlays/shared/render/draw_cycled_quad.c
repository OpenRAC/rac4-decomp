/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef int Quad __attribute__((mode(TI)));
typedef struct { Quad a,b,c; } Triple;
typedef struct { Triple t; Quad q; } Draw;
extern int game_frame_count;
extern char D_00222268[];
extern void draw_ring_strip_shell(void*,int,Draw*,int,float,float,float,float,int,void*,int);
/* Copies four quadwords into a local record and draws it through `draw_ring_strip_shell`, with one value
   that runs from -1 to 1 over period frames. */
void draw_cycled_quad(Triple *corners, Quad last_corner, void *p, int k, float x, float y, int period)
{
    Draw record;
    float phase=(float)(game_frame_count % period)/(float)period;
    record.t=*corners;
    record.q=last_corner;
    draw_ring_strip_shell(D_00222268,2,&record,k,0.1f,x-y,x,phase+phase-1.0f,0,p,2);
}

