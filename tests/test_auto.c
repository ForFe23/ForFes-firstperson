#include "auto_gate.h"
#include <assert.h>
#include <stdio.h>
#define T(n,e) do{assert(e);puts("PASS " n);}while(0)
int main(void){
 struct fp_gate g={0};
 for(int i=0;i<300;i++)assert(fp_tick(&g,CAM_READY,0)==FP_WAIT);
 T("main menu never applies",g.good==0);
 T("first loaded player tick waits",fp_tick(&g,CAM_READY,123)==FP_WAIT);
 T("second tick waits",fp_tick(&g,CAM_READY,123)==FP_WAIT);
 T("third stable tick applies",fp_tick(&g,CAM_READY,123)==FP_GO);
 g=(struct fp_gate){0};fp_tick(&g,CAM_READY,123);fp_tick(&g,CAM_READY,123);
 T("player change resets stability",fp_tick(&g,CAM_READY,456)==FP_WAIT&&g.good==1);
 T("player disappearance resets",fp_tick(&g,CAM_READY,0)==FP_WAIT&&g.good==0);
 fp_tick(&g,CAM_READY,123);
 T("process exit resets",fp_tick(&g,CAM_GONE,0)==FP_WAIT&&g.good==0);
 g=(struct fp_gate){0};
 for(int i=1;i<FP_BAD_TICKS;i++)assert(fp_tick(&g,CAM_BUILD,0)==FP_WAIT);
 T("persistent build mismatch refuses",fp_tick(&g,CAM_BUILD,0)==FP_REFUSE);
 g=(struct fp_gate){0};
 for(int i=1;i<FP_BAD_TICKS;i++)assert(fp_tick(&g,CAM_CONFLICT,0)==FP_WAIT);
 T("persistent conflict refuses",fp_tick(&g,CAM_CONFLICT,0)==FP_REFUSE);
 g=(struct fp_gate){0};
 for(int i=1;i<FP_READ_TICKS;i++)assert(fp_tick(&g,CAM_UNREADABLE,0)==FP_WAIT);
 T("persistent unavailable read refuses",fp_tick(&g,CAM_UNREADABLE,0)==FP_REFUSE);
 g=(struct fp_gate){0};fp_tick(&g,CAM_BUILD,0);
 T("transient loading mismatch recovers",fp_tick(&g,CAM_READY,123)==FP_WAIT&&g.bad==0);
 T("already applied never writes",fp_tick(&g,CAM_ALREADY,0)==FP_ALREADY);
 T("write failure never retries",fp_tick(&g,CAM_WRITE,0)==FP_REFUSE);
}
