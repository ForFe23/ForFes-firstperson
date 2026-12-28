#pragma once
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "camera.h"
/* Same native request layout and entry point used by the supplied upstream main.c. */
typedef struct { char pad[45]; char msg[3075]; } fp_notify_t;
int sceKernelSendNotificationRequest(int, fp_notify_t *, size_t, int);
static inline int fp_notify(const char *message){
    fp_notify_t req;memset(&req,0,sizeof req);
    snprintf(req.msg,sizeof req.msg,"ForFes-firstperson: %s",message);
    return sceKernelSendNotificationRequest(0,&req,sizeof req,0);
}
static inline const char *fp_result_message(int r){
    switch(r){
      case CAM_READY:return "LISTO: 01.003.001 verificada. Modo diagnostico, sin cambios.";
      case CAM_APPLIED:return "PARCHE APLICADO: ambas zonas verificadas. Prueba R3 + derecha a pie.";
      case CAM_ALREADY:return "Parche ya presente. Prueba R3 + derecha a pie.";
      case CAM_GONE:return "Proceso cambiado. Operacion detenida; cierra el juego antes de reintentar.";
      case CAM_UNREADABLE:return "Memoria no legible o bloqueada. Validacion rechazada.";
      case CAM_BUILD:return "Version de juego no compatible. Sin cambios.";
      case CAM_CONFLICT:return "Conflicto de camara. Operacion detenida; revisa log.txt.";
      case CAM_WRITE:return "ERROR al escribir. Cierra GTA VI; no fuerces el parche.";
      default:return "Error desconocido. Revisa log.txt.";
    }
}
