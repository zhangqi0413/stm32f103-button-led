#ifndef STM32F103_H
#define STM32F103_H

#include <stdint.h>

/* RCC */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef;

/* GPIO */
typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

/* USART */
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

/* EXTI */
typedef struct {
    volatile uint32_t IMR;
    volatile uint32_t EMR;
    volatile uint32_t RTSR;
    volatile uint32_t FTSR;
    volatile uint32_t SWIER;
    volatile uint32_t PR;
} EXTI_TypeDef;

/* SysTick */
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_TypeDef;

#define RCC      ((RCC_TypeDef *)0x40021000UL)
#define GPIOA    ((GPIO_TypeDef *)0x40010800UL)
#define GPIOC    ((GPIO_TypeDef *)0x40011000UL)
#define USART1   ((USART_TypeDef *)0x40013800UL)
#define EXTI     ((EXTI_TypeDef *)0x40010400UL)
#define SysTick  ((SysTick_TypeDef *)0xE000E010UL)

#define AFIO_EXTICR1 (*(volatile uint32_t *)0x40010008UL)
#define NVIC_ISER0   (*(volatile uint32_t *)0xE000E100UL)

/* RCC_APB2ENR bits */
#define RCC_APB2ENR_AFIOEN    (1u << 0)
#define RCC_APB2ENR_IOPAEN    (1u << 2)
#define RCC_APB2ENR_IOPCEN    (1u << 4)
#define RCC_APB2ENR_USART1EN  (1u << 14)

/* SysTick CTRL bits */
#define SYSTICK_CTRL_ENABLE    (1u << 0)
#define SYSTICK_CTRL_TICKINT   (1u << 1)
#define SYSTICK_CTRL_CLKSOURCE (1u << 2)

#endif /* STM32F103_H */
