/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"
typedef int Quad __attribute__((mode(TI)));
typedef struct { Quad a,b,c; } Triple;
typedef struct { Triple t; Quad q; } Draw;
extern int game_frame_count;
extern char D_00222268[];
extern void func_00450FC8(void*,int,Draw*,int,float,float,float,float,int,void*,int);
/* Copies four quadwords into a local record and draws it through func_00450FC8, with one value
   that runs from -1 to 1 over period frames. */
void func_L00_00581E68(Triple *corners, Quad last_corner, void *p, int k, float x, float y, int period)
{
    Draw record;
    float phase=(float)(game_frame_count % period)/(float)period;
    record.t=*corners;
    record.q=last_corner;
    func_00450FC8(D_00222268,2,&record,k,0.1f,x-y,x,phase+phase-1.0f,0,p,2);
}

