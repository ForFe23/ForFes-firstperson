#pragma once
#include <stdint.h>
#include <stddef.h>
struct cam_io { void *ctx; int (*read)(void *,uint64_t,void *,size_t); int (*write)(void *,uint64_t,const void *,size_t); int (*same)(void *,uint64_t); };
enum { CAM_READY=0,CAM_APPLIED=1,CAM_ALREADY=2,CAM_GONE=-1,CAM_UNREADABLE=-2,CAM_BUILD=-3,CAM_CONFLICT=-4,CAM_WRITE=-5 };
int camera_patch(struct cam_io *,uint64_t,int);
