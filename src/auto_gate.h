#pragma once
#include "camera.h"
/* One tick per second. Never retry a write, only read-only checks.
   A loaded player is a readiness heuristic, not a proof of story mode. */
#define FP_STABLE_TICKS 3
#define FP_BAD_TICKS 60
#define FP_READ_TICKS 120
struct fp_gate { unsigned good, bad; int last; uint64_t player; };
enum { FP_WAIT=0, FP_GO=1, FP_ALREADY=2, FP_REFUSE=3 };
static inline int fp_tick(struct fp_gate *g,int check,uint64_t player) {
    if(check==CAM_ALREADY)return FP_ALREADY;
    if(check==CAM_READY){
        g->bad=0;g->last=check;
        if(!player){g->good=0;g->player=0;return FP_WAIT;}
        if(g->player!=player){g->player=player;g->good=0;}
        return ++g->good>=FP_STABLE_TICKS?FP_GO:FP_WAIT;
    }
    g->good=0;g->player=0;
    if(check==CAM_GONE){g->bad=0;g->last=0;return FP_WAIT;}
    if(g->last!=check){g->last=check;g->bad=0;}
    ++g->bad;
    if(check==CAM_UNREADABLE)return g->bad>=FP_READ_TICKS?FP_REFUSE:FP_WAIT;
    if(check==CAM_BUILD||check==CAM_CONFLICT)return g->bad>=FP_BAD_TICKS?FP_REFUSE:FP_WAIT;
    return FP_REFUSE;
}
