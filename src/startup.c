#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;
extern int main(void);

void Reset_Handler(void);
void Default_Handler(void);
void SysTick_Handler(void);
void EXTI0_IRQHandler(void);

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {
        *dst++ = *src++;
    }
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0u;
    }

    main();
    for (;;) {
    }
}

void Default_Handler(void)
{
    for (;;) {
    }
}

/* 向量表放在 .isr_vector 段（链接脚本把它放在 0x08000000） */
__attribute__((section(".isr_vector"), used))
const void *const g_vectors[] = {
    [0]  = (const void *)&_estack,
    [1]  = (const void *)Reset_Handler,
    [2]  = (const void *)Default_Handler,   /* NMI */
    [3]  = (const void *)Default_Handler,   /* HardFault */
    [4]  = (const void *)Default_Handler,   /* MemManage */
    [5]  = (const void *)Default_Handler,   /* BusFault */
    [6]  = (const void *)Default_Handler,   /* UsageFault */
    [7]  = (const void *)Default_Handler,
    [8]  = (const void *)Default_Handler,
    [9]  = (const void *)Default_Handler,
    [10] = (const void *)Default_Handler,
    [11] = (const void *)Default_Handler,   /* SVCall */
    [12] = (const void *)Default_Handler,   /* DebugMon */
    [13] = (const void *)Default_Handler,
    [14] = (const void *)Default_Handler,   /* PendSV */
    [15] = (const void *)SysTick_Handler,
    [16 + 6] = (const void *)EXTI0_IRQHandler,  /* EXTI0_IRQn = 6 */
};
