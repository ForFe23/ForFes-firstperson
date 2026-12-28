#include "camera.h"
#include "camera_data.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define BASE 0x12340000ull
struct mock {unsigned char sig[3][16],sites[2][256]; int writes,locked,fail,gone,second_fail;};
static void decode(const char *s,unsigned char *b,size_t n){for(size_t i=0;i<n;i++){unsigned v;assert(sscanf(s+i*2,"%2x",&v)==1);b[i]=v;}}
static void reset(struct mock *m){memset(m,0,sizeof(*m));for(int i=0;i<3;i++)memcpy(m->sig[i],game_signatures[i].bytes,16);for(int i=0;i<2;i++)decode(g2[i].orig,m->sites[i],g2[i].n);}
static int rd(void *v,uint64_t a,void *p,size_t n){struct mock*m=v;if(m->fail)return -1;if(m->locked)return 0;for(int i=0;i<3;i++)if(a==BASE+game_signatures[i].rva&&n==16){memcpy(p,m->sig[i],n);return 0;}for(int i=0;i<2;i++)if(a==BASE+g2[i].rva&&n==g2[i].n){memcpy(p,m->sites[i],n);return 0;}return -1;}
static int wr(void*v,uint64_t a,const void*p,size_t n){struct mock*m=v;for(int i=0;i<2;i++)if(a==BASE+g2[i].rva&&n==g2[i].n){assert(i==m->writes);if(i==1&&m->second_fail)return -1;memcpy(m->sites[i],p,n);m->writes++;return 0;}assert(0);return -1;}
static int same(void*v,uint64_t b){return b==BASE&&!((struct mock*)v)->gone;}
#define T(name,expr) do {assert(expr);puts("PASS " name);}while(0)
int main(void){struct mock m;struct cam_io io={&m,rd,wr,same};
reset(&m);T("read-only matching",camera_patch(&io,BASE,1)==CAM_READY&&m.writes==0);
reset(&m);T("apply exact originals cave then hook",camera_patch(&io,BASE,0)==CAM_APPLIED&&m.writes==2);
T("already applied no rewrite",camera_patch(&io,BASE,0)==CAM_ALREADY&&m.writes==2);
reset(&m);m.locked=1;T("locked silent read refuses",camera_patch(&io,BASE,0)==CAM_UNREADABLE&&m.writes==0);
reset(&m);m.fail=1;T("read error refuses",camera_patch(&io,BASE,0)==CAM_UNREADABLE&&m.writes==0);
reset(&m);m.sig[0][0]^=1;T("wrong version refuses",camera_patch(&io,BASE,0)==CAM_BUILD&&m.writes==0);
reset(&m);m.sites[0][0]^=1;T("foreign cave refuses",camera_patch(&io,BASE,0)==CAM_CONFLICT&&m.writes==0);
reset(&m);m.sites[1][0]^=1;T("foreign hook refuses",camera_patch(&io,BASE,0)==CAM_CONFLICT&&m.writes==0);
reset(&m);decode(g2[0].new_,m.sites[0],g2[0].n);T("partial group refuses",camera_patch(&io,BASE,0)==CAM_CONFLICT&&m.writes==0);
reset(&m);m.gone=1;T("process changed refuses",camera_patch(&io,BASE,0)==CAM_GONE&&m.writes==0);
reset(&m);m.second_fail=1;T("second write failure stops",camera_patch(&io,BASE,0)==CAM_WRITE&&m.writes==1);
return 0;}
