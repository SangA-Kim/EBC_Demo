#include "battery_mgr.h"
#include "engine_ctrl.h"  /* isHighDriverDemand() */

int_t limitChargePower(int_t base, int_t raw)
{
    if (isHighDriverDemand(raw))
    {  
        return (base / 2); 
     }                 
    return (base > CHARGE_CAP_KW) ? CHARGE_CAP_KW : base;
}

bool isChargeAllowed(int_t raw)
{
    return !isHighDriverDemand(raw);
}
