#include "session.h"
#include <assert.h>
#include <stdio.h>
#define T(n,e) do{assert(e);puts("PASS " n);}while(0)
int main(void){
 struct fp_session s={0};
 T("no game initial idle",fp_observe(&s,0,0,0,0)==SESSION_IDLE);
 T("process appears",fp_observe(&s,1,137,10,123)==SESSION_NEW);
 T("same process preapply active",fp_observe(&s,1,137,10,123)==SESSION_ACTIVE);
 fp_complete(&s);
 T("same process postapply held",fp_observe(&s,1,137,10,123)==SESSION_HOLD);
 T("proc list failure does not rearm",fp_observe(&s,-1,0,0,0)==SESSION_ERROR&&s.terminal);
 T("one missing sample not close",fp_observe(&s,0,0,0,0)==SESSION_IDLE&&s.terminal);
 T("same process returns without duplicate write",fp_observe(&s,1,137,10,123)==SESSION_HOLD);
 fp_observe(&s,0,0,0,0);
 T("two missing samples close event",fp_observe(&s,0,0,0,0)==SESSION_CLOSED&&s.terminal);
 T("close event once",fp_observe(&s,0,0,0,0)==SESSION_IDLE);
 T("same old identity remains held after absence",fp_observe(&s,1,137,10,123)==SESSION_HOLD);
 T("new pid new session",fp_observe(&s,1,145,20,0)==SESSION_NEW&&!s.terminal);
 fp_complete(&s);
 T("reused pid with new start time rearms",fp_observe(&s,1,145,21,0)==SESSION_NEW&&!s.terminal);
 fp_complete(&s);
 T("microsecond start distinction",fp_observe(&s,1,145,21,1)==SESSION_NEW&&!s.terminal);
 fp_complete(&s);
 for(int i=0;i<1000;i++)assert(fp_observe(&s,1,145,21,1)==SESSION_HOLD);
 T("long session never reapplies",s.terminal);
 T("direct process replacement without observed exit rearms",fp_observe(&s,1,146,22,0)==SESSION_NEW&&!s.terminal);
 fp_complete(&s);fp_observe(&s,0,0,0,0);fp_observe(&s,-1,0,0,0);
 T("unreliable list resets close counter",fp_observe(&s,0,0,0,0)==SESSION_IDLE&&s.terminal);
}
