#ifndef CALIBRATION_H
#define CALIBRATION_H
#include "types.h"

void setPedalFilterCoef(float pct);   /* 50~100% */
float  getPedalFilterCoef(void);      /* 현재 percent */

#endif
