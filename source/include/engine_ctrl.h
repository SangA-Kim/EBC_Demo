#ifndef ENGINE_CTRL_H
#define ENGINE_CTRL_H
#include "vehicle_config.h"

#define MAX_RPM 6000

//static int_t  filterPedal(int_t rawPedal);              /* 0~100% */
bool isHighDriverDemand(int_t rawPedal);       /* >=80%? */

#endif
