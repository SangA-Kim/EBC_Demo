#ifndef VEHICLE_CONFIG_H
#define VEHICLE_CONFIG_H

#include "types.h"

/* === Runtime_calibration이 아닌, 컴파일 타임 ‘차량 기본값’ === */
#define HIGH_DEMAND_THRESH_PCT   0.80f   /* 운전자 고요구 임계값 [%] */
#define CHARGE_CAP_KW            50   /* 평상시 충전 상한 [kW]   */

#endif
