#include "camera.h"
#include "camera_data.h"
#include <stdio.h>
#include <string.h>
#define N (sizeof(g2)/sizeof(g2[0]))
#define MAX 256
static int decode(const char *h, unsigned char *b, size_t n) {
    if(strlen(h)!=n*2 || n>MAX) return -1;
    for(size_t i=0;i<n;i++){ unsigned v; if(sscanf(h+2*i,"%2x",&v)!=1) return -1; b[i]=(unsigned char)v; }
    return 0;
}
/* Double-read with differing sentinels: mdbg may report success but leave locked pages untouched. */
static int checked_read(struct cam_io *io,uint64_t a,unsigned char *p,size_t n){
    unsigned char q[MAX]; if(n>MAX)return -1;
    memset(p,0x5a,n); memset(q,0xa5,n);
    if(io->read(io->ctx,a,p,n)||io->read(io->ctx,a,q,n)||memcmp(p,q,n))return -1;
    return 0;
}
static int classify(struct cam_io *io,uint64_t base,size_t i,unsigned char *old,unsigned char *nw){
    unsigned char cur[MAX]; const struct pline *l=&g2[i];
    if(decode(l->orig,old,l->n)||decode(l->new_,nw,l->n)||checked_read(io,base+l->rva,cur,l->n))return -1;
    return !memcmp(cur,old,l->n)?0:!memcmp(cur,nw,l->n)?1:2;
}
int camera_patch(struct cam_io *io,uint64_t base,int dry){
    unsigned char old[N][MAX],nw[N][MAX],cur[MAX]; int state[N];
    if(!base||!io->same(io->ctx,base))return CAM_GONE;
    for(size_t i=0;i<sizeof(game_signatures)/sizeof(game_signatures[0]);i++){
        const struct game_window *s=&game_signatures[i];
        if(checked_read(io,base+s->rva,cur,sizeof(s->bytes)))return CAM_UNREADABLE;
        if(memcmp(cur,s->bytes,sizeof(s->bytes)))return CAM_BUILD;
    }
    for(size_t i=0;i<N;i++){
        state[i]=classify(io,base,i,old[i],nw[i]);
        if(state[i]<0)return CAM_UNREADABLE;
        if(state[i]==2)return CAM_CONFLICT;
    }
    if(state[0]==1&&state[1]==1)return CAM_ALREADY;
    if(state[0]!=0||state[1]!=0)return CAM_CONFLICT;
    if(dry)return CAM_READY;
    /* Write cave first, then entry hook. Revalidate immediately before every write.
       Never attempt rollback of uncertain/foreign bytes; a failed cave with untouched hook remains inert. */
    for(size_t i=0;i<N;i++){
        const struct pline *l=&g2[i]; uint64_t a=base+l->rva;
        if(!io->same(io->ctx,base))return CAM_GONE;
        if(i && (checked_read(io,base+g2[0].rva,cur,g2[0].n)||memcmp(cur,nw[0],g2[0].n)))return CAM_CONFLICT;
        if(checked_read(io,a,cur,l->n)||memcmp(cur,old[i],l->n))return CAM_CONFLICT;
        if(io->write(io->ctx,a,nw[i],l->n))return CAM_WRITE;
        if(checked_read(io,a,cur,l->n)||memcmp(cur,nw[i],l->n))return CAM_WRITE;
    }
    return CAM_APPLIED;
}
