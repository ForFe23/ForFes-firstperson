#include "notify.h"
#include <assert.h>
static int called;
int sceKernelSendNotificationRequest(int a, fp_notify_t *r,size_t n,int d){assert(a==0&&d==0);assert(n==3120);assert(!strncmp(r->msg,"ForFes-firstperson: ",sizeof("ForFes-firstperson: ")-1));for(size_t i=0;i<45;i++)assert(r->pad[i]==0);assert(memchr(r->msg,0,sizeof r->msg));called++;return 0;}
int main(void){
    assert(!fp_notify("Payload iniciado"));
    assert(strstr(fp_result_message(CAM_READY),"sin cambios"));
    assert(strstr(fp_result_message(CAM_APPLIED),"PARCHE APLICADO"));
    assert(strstr(fp_result_message(CAM_CONFLICT),"Conflicto"));
    assert(strstr(fp_result_message(CAM_WRITE),"ERROR"));
    int codes[]={CAM_READY,CAM_APPLIED,CAM_ALREADY,CAM_GONE,CAM_UNREADABLE,CAM_BUILD,CAM_CONFLICT,CAM_WRITE};
    for(size_t i=0;i<sizeof codes/sizeof codes[0];i++)assert(!fp_notify(fp_result_message(codes[i])));
    assert(called==9);puts("PASS notification layout and all eight outcome messages");
}
