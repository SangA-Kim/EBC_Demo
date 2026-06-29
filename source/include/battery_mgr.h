#ifndef BATTERY_MGR_H
#define BATTERY_MGR_H
#include "vehicle_config.h"

int_t  limitChargePower(int_t base, int_t raw); /* 충전 제한 */
bool isChargeAllowed(int_t raw);               /* true=충전가능 */

#endif
