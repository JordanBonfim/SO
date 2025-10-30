#ifndef RESOURCE_MONITOR_H
#define RESOURCE_MONITOR_H

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Operações do monitor
void initMonitor();
void destroyMonitor();

void* barber(void* arg);
void* client(void* arg);

#endif
