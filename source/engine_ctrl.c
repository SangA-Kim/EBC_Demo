#include "engine_ctrl.h"
#include "calibration.h"

static int_t filterPedal(int_t rawPedal)
{
    float coef     = getPedalFilterCoef();
    float scaled = ((float)rawPedal) * coef;
    int_t filtered = (int_t)scaled;

    return (filtered > 100) ? 100 : filtered;
}

bool isHighDriverDemand(int_t rawPedal)
{
    float pct = ((float)filterPedal(rawPedal))/100.0f;
    return (pct >= HIGH_DEMAND_THRESH_PCT);
}
