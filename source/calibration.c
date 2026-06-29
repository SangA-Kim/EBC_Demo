#include "calibration.h"
static float g_pedalFilterCoef = 0.70f;

void setPedalFilterCoef(float pct)
{
    if ((pct >= 0.50f) && (pct <= 1.00f))     /* ★ */
    {
        g_pedalFilterCoef = pct;
    }
}

float getPedalFilterCoef(void)
{
    return g_pedalFilterCoef;
}
