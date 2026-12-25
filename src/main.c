#include <stdint.h>
#include "stm32f103.h"

static volatile uint32_t g_ms = 0;        /* SysTick 1 ms 时基 */
static volatile uint32_t g_mode = 0;      /* 0 = 慢闪 500ms, 1 = 快闪 100ms, 2 = 常亮 */
static volatile uint32_t g_events = 0;    /* 有效按键事件计数 */
static volatile uint32_t g_last_press = 0;

static const char *const g_mode_name[] = {
    "slow blink (500 ms)",
    "fast blink (100 ms)",
    "steady on",
};

/* ---------------- USART1 ---------------- */

static void uart_putc(char c)
{
    while (!(USART1->SR & (1u << 7))) {   /* TXE: transmit data register empty */
    }
    USART1->DR = (uint32_t)(uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s != '\0') {
        uart_putc(*s++);
    }
}

static void uart_put_u32(uint32_t v)
{
    char buf[10];
    int i = 0;

    if (v == 0u) {
        uart_putc('0');
        return;
    }
    while (v > 0u) {
        buf[i++] = (char)('0' + (v % 10u));
        v /= 10u;
    }
    while (i > 0) {
        uart_putc(buf[--i]);
    }
}

/* ---------------- 初始化 ---------------- */

static void clock_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPAEN |
                    RCC_APB2ENR_IOPCEN | RCC_APB2ENR_USART1EN;
}

static void gpio_init(void)
{
    /* PC13: 板载 LED，推挽输出（低电平点亮） */
    GPIOC->CRH &= ~(0xFu << 20);
    GPIOC->CRH |= (0x2u << 20);
    GPIOC->ODR |= (1u << 13);          /* 初始灭 */

    /* PA0: 按键输入，上拉 */
    GPIOA->CRL &= ~0xFu;
    GPIOA->CRL |= 0x8u;                /* CNF=10, MODE=00 */
    GPIOA->ODR |= 1u;

    /* PA9: USART1_TX 复用推挽 50MHz; PA10: USART1_RX 浮空输入 */
    GPIOA->CRH &= ~((0xFu << 4) | (0xFu << 8));
    GPIOA->CRH |= (0xBu << 4) | (0x4u << 8);
}

static void exti_init(void)
{
    AFIO_EXTICR1 &= ~0xFu;             /* EXTI0 映射到 PA0 */
    EXTI->RTSR &= ~1u;
    EXTI->FTSR |= 1u;                  /* 下降沿触发 */
    EXTI->IMR |= 1u;
    NVIC_ISER0 |= (1u << 6);           /* EXTI0_IRQn = 6 */
}

static void usart1_init(void)
{
    USART1->BRR = 0x45u;               /* 8MHz / (16 * 4.3125) = 115200 */
    USART1->CR1 = (1u << 13) | (1u << 3) | (1u << 2);  /* UE | TE | RE */
}

static void systick_init(void)
{
    SysTick->LOAD = 8000u - 1u;        /* HSI 8MHz -> 1 ms */
    SysTick->VAL = 0u;
    SysTick->CTRL = SYSTICK_CTRL_CLKSOURCE | SYSTICK_CTRL_TICKINT | SYSTICK_CTRL_ENABLE;
}

/* ---------------- 中断 ---------------- */

void SysTick_Handler(void)
{
    g_ms++;
}

void EXTI0_IRQHandler(void)
{
    if ((EXTI->PR & 1u) != 0u) {
        EXTI->PR = 1u;                 /* 写 1 清除挂起位 */

        /* 软件消抖：两次有效按下至少间隔 30 ms */
        if ((g_ms - g_last_press) >= 30u) {
            g_last_press = g_ms;
            g_mode = (g_mode + 1u) % 3u;
            g_events++;
        }
    }
}

/* ---------------- 主循环 ---------------- */

int main(void)
{
    uint32_t printed = 0;
    uint32_t last_toggle = 0;
    uint32_t last_heartbeat = 0;

    clock_init();
    gpio_init();
    exti_init();
    usart1_init();
    systick_init();

    uart_puts("BOOT stm32f103-button-led\r\n");

    for (;;) {
        if (g_events != printed) {
            printed = g_events;
            uart_puts("button: mode=");
            uart_put_u32(g_mode);
            uart_puts(" (");
            uart_puts(g_mode_name[g_mode]);
            uart_puts(")\r\n");
            last_toggle = g_ms;
        }

        if (g_mode == 0u) {
            if ((g_ms - last_toggle) >= 500u) {
                last_toggle = g_ms;
                GPIOC->ODR ^= (1u << 13);
            }
        } else if (g_mode == 1u) {
            if ((g_ms - last_toggle) >= 100u) {
                last_toggle = g_ms;
                GPIOC->ODR ^= (1u << 13);
            }
        } else {
            GPIOC->ODR &= ~(1u << 13);  /* 常亮 */
        }

        if ((g_ms - last_heartbeat) >= 1000u) {
            last_heartbeat = g_ms;
            uart_puts("t=");
            uart_put_u32(g_ms);
            uart_puts(" ms, mode=");
            uart_put_u32(g_mode);
            uart_puts("\r\n");
        }
    }
}
