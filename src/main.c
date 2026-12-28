#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include "auto_gate.h"
#include "session.h"
#include <ps5/kernel.h>
#include <ps5/mdbg.h>
#include "proc_list.h"
#include "phys_mem.h"
#include "camera.h"
#include "notify.h"
#define DIR "/data/firstperson-01547"
struct target { pid_t pid; struct timeval start; uint64_t cr3; };
static int match(const struct kinfo_proc *ki,void *ctx){
    struct target *t=ctx; char title[16];
    if(strncmp(ki->ki_comm,"eboot.bin",9)||title_of(ki->ki_pid,title)||strcmp(title,"PPSA01547"))return 0;
    t->pid=ki->ki_pid;t->start=ki->ki_start;return 1;
}
static int same(void *ctx,uint64_t base){
    struct target *a=ctx,b={0};proc_each(match,&b);
    return a->pid==b.pid && a->start.tv_sec==b.start.tv_sec && a->start.tv_usec==b.start.tv_usec && eboot_base(a->pid)==base && proc_cr3(a->pid)==a->cr3;
}
static int read_game(void *ctx,uint64_t va,void *p,size_t len){
    struct target *t=ctx; unsigned char *b=p;
    while(len){size_t c=0x1000-(va&0xfff);if(c>len)c=len;
        if(mdbg_copyout(t->pid,(intptr_t)va,b,c))return -1;
        va+=c;b+=c;len-=c;}
    return 0;
}
/* Original upstream physical writer, used only after camera_patch has confirmed every target through mdbg.
   No physical reads of game text and no fallback on refused reads. */
static int write_game(void *ctx,uint64_t va,const void *buf,size_t len){
    struct target *t=ctx; if(proc_cr3(t->pid)!=t->cr3)return -1;g_cr3=t->cr3;
    return phys_rw(va,(void *)buf,len,1);
}

/* Leonida 3.1.0 shared.h / look_tick, 01.003.001. Read via mdbg only. */
#define PLAYER_PED 0xDBF8000u
#define LOCK_PORT 47993
static uint64_t player_ready(struct target *t,uint64_t base){
    uint64_t a=0x5a5a5a5a5a5a5a5aULL,b=0xa5a5a5a5a5a5a5a5ULL;
    if(!same(t,base)||read_game(t,base+PLAYER_PED,&a,sizeof a)||
       read_game(t,base+PLAYER_PED,&b,sizeof b)||a!=b||!a)return 0;
    return a;
}
static int finish(FILE *f,int lock,int r,const char *message){
    fprintf(f,"%s (%d)\n",message,r);fclose(f);close(lock);
    fp_notify(message);return r<0;
}
int main(void){
    struct sockaddr_in sa;memset(&sa,0,sizeof sa);
    sa.sin_family=AF_INET;sa.sin_port=htons(LOCK_PORT);sa.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    int lock=socket(AF_INET,SOCK_DGRAM,0);
    if(lock<0||bind(lock,(struct sockaddr *)&sa,sizeof sa)){
        if(lock>=0)close(lock);
        fp_notify("Ya hay una instancia activa o el puerto local no esta disponible. Sin cambios.");return 1;
    }
    mkdir(DIR,0777);FILE *f=fopen(DIR "/log.txt","w");
    if(!f){close(lock);fp_notify("Error: no se pudo abrir log.txt. Sin cambios.");return 1;}
    uint32_t fw=kernel_get_fw_version();fprintf(f,"ForFes-firstperson Resident v2.1 fw=%08x\n",fw);fflush(f);
    if((fw&0xffff0000u)!=0x14400000u)
        return finish(f,lock,-1,"Firmware no compatible. Sin cambios.");
    const int dry=access(DIR "/check.txt",F_OK)==0;
    fprintf(f,"mode=%s; waiting for PPSA01547\n",dry?"check":"auto");fflush(f);
    fp_notify(dry?"Monitor diagnostico listo. Abre GTA VI.":"Monitor listo. Abre GTA VI cuando quieras.");
    struct fp_session session={0};uint64_t prevbase=0,prevcr3=0;struct fp_gate gate={0};
    int world_notice=0,last_check=999;
    for(;;){
        if(access(DIR "/stop.txt",F_OK)==0)
            return finish(f,lock,0,"Monitor detenido por stop.txt. No revierte parches previos.");
        struct target t={0};int found=proc_each(match,&t);
        int event=fp_observe(&session,found,t.pid,t.start.tv_sec,t.start.tv_usec);
        if(event==SESSION_IDLE||event==SESSION_ERROR||event==SESSION_CLOSED){
            /* Missing observations break the readiness streak, but NEVER
               forget a completed identity or treat it as a fresh game. */
            gate=(struct fp_gate){0};prevbase=0;prevcr3=0;
            if(event==SESSION_CLOSED){
                fprintf(f,"Game disappeared; monitor rearmed for a new process\n");fflush(f);
                fp_notify("GTA VI cerrado. Esperando la siguiente sesion.");
            }
            sleep(1);continue;
        }
        if(event==SESSION_HOLD){sleep(2);continue;}
        if(event==SESSION_NEW){
            fprintf(f,"PPSA01547 detected pid=%d start=%lld.%06lld\n",t.pid,
                (long long)t.start.tv_sec,(long long)t.start.tv_usec);fflush(f);
            fp_notify("GTA VI detectado. Esperando a que cargue el mundo...");
            prevbase=0;prevcr3=0;gate=(struct fp_gate){0};world_notice=0;last_check=999;
        }
        uint64_t base=eboot_base(t.pid);t.cr3=proc_cr3(t.pid);
        if(!base||!t.cr3){gate=(struct fp_gate){0};sleep(1);continue;}
        if(base!=prevbase||t.cr3!=prevcr3){
            prevbase=base;prevcr3=t.cr3;gate=(struct fp_gate){0};world_notice=0;last_check=999;
            fprintf(f,"pid=%d base=%llx\n",t.pid,(unsigned long long)base);fflush(f);
        }
        struct cam_io io={&t,read_game,write_game,same};
        int check=camera_patch(&io,base,1);
        if(check!=last_check){fprintf(f,"Check result=%d\n",check);fflush(f);last_check=check;}
        uint64_t player=check==CAM_READY?player_ready(&t,base):0;
        if(check==CAM_READY&&!world_notice){
            world_notice=1;fprintf(f,"Build and camera verified; waiting for loaded player\n");fflush(f);
        }
        int action=fp_tick(&gate,check,player);
        if(action==FP_ALREADY||action==FP_REFUSE){
            fp_complete(&session);
            fprintf(f,"%s (%d); waiting for a new process\n",fp_result_message(check),check);fflush(f);
            fp_notify(fp_result_message(check));sleep(2);continue;
        }
        if(action==FP_GO){
            /* Check cancel and same player/process once more before any write. */
            if(access(DIR "/stop.txt",F_OK)==0)
                return finish(f,lock,0,"Monitor detenido por stop.txt. No revierte parches previos.");
            if(player_ready(&t,base)!=player){gate=(struct fp_gate){0};sleep(1);continue;}
            fprintf(f,"Player stable; %s\n",dry?"diagnostic only":"applying camera");fflush(f);
            /* Complete this identity before the one allowed write attempt.
               A failed write stops the whole monitor; no auto retries. */
            fp_complete(&session);
            if(dry){
                fprintf(f,"READY (diagnostic); waiting for new process\n");fflush(f);
                fp_notify("LISTO: version y jugador verificados. Diagnostico, sin cambios.");
                sleep(2);continue;
            }
            int r=camera_patch(&io,base,0);
            if(r!=CAM_APPLIED&&r!=CAM_ALREADY)
                return finish(f,lock,r<0?r:CAM_WRITE,fp_result_message(r));
            fprintf(f,"%s (%d); waiting for new process\n",fp_result_message(r),r);fflush(f);
            fp_notify(fp_result_message(r));sleep(2);continue;
        }
        sleep(1);
    }
}
