#pragma once
#include <stdint.h>
/* Identity is process start time plus PID. Keep a completed identity even
   through missing process-list results, base changes or a game suspension. */
struct fp_session {
    int64_t pid,sec,usec;
    unsigned misses;
    int known, present, terminal;
};
enum { SESSION_IDLE,SESSION_NEW,SESSION_ACTIVE,SESSION_HOLD,SESSION_CLOSED,SESSION_ERROR };
static inline int fp_observe(struct fp_session *s,int found,int64_t pid,int64_t sec,int64_t usec){
    if(found<0){s->misses=0;return SESSION_ERROR;}
    if(!found||!pid){
        if(s->present&&++s->misses>=2){s->present=0;return SESSION_CLOSED;}
        return SESSION_IDLE;
    }
    if(!s->known||s->pid!=pid||s->sec!=sec||s->usec!=usec){
        *s=(struct fp_session){.pid=pid,.sec=sec,.usec=usec,.known=1,.present=1};
        return SESSION_NEW;
    }
    s->misses=0;s->present=1;
    return s->terminal?SESSION_HOLD:SESSION_ACTIVE;
}
static inline void fp_complete(struct fp_session *s){if(s->known)s->terminal=1;}
