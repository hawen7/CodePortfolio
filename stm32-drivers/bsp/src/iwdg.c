#include "iwdg.h"

/* LSI 约 32kHz，预分频 64 -> 500Hz，重载值 = timeout_ms / 2 */
void bsp_iwdg_init(uint32_t timeout_ms)
{
    IWDG->KR = IWDG_KR_UNLOCK;
    IWDG->PR = 4u;                                   /* /64 */
    uint32_t rlr = timeout_ms / 2u;
    if (rlr > 0xFFFu) rlr = 0xFFFu;
    if (rlr == 0) rlr = 1;
    IWDG->RLR = rlr;
    IWDG->KR = IWDG_KR_RELOAD;
    IWDG->KR = IWDG_KR_START;
}

void bsp_iwdg_feed(void) { IWDG->KR = IWDG_KR_RELOAD; }
