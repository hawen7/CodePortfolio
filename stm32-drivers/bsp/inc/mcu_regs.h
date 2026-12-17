#ifndef MCU_REGS_H
#define MCU_REGS_H
/* STM32F407 寄存器映射（按 RM0090 精简），仅列出本 BSP 用到的寄存器 */
#include <stdint.h>

#define __IO volatile
#define PERIPH_BASE       0x40000000UL
#define APB1_BASE         (PERIPH_BASE + 0x00000000UL)
#define APB2_BASE         (PERIPH_BASE + 0x00010000UL)
#define AHB1_BASE         (PERIPH_BASE + 0x00020000UL)
#define AHB2_BASE         (PERIPH_BASE + 0x10000000UL)

typedef struct { __IO uint32_t CR, PLLCFGR, CFGR, CIR, AHB1RSTR, AHB2RSTR, AHB3RSTR,
                 RESERVED0, APB1RSTR, APB2RSTR, RESERVED1[2], AHB1ENR, AHB2ENR,
                 AHB3ENR, RESERVED2, APB1ENR, APB2ENR, RESERVED3[2], AHB1LPENR,
                 AHB2LPENR, AHB3LPENR, RESERVED4, APB1LPENR, APB2LPENR, RESERVED5[2],
                 BDCR, CSR, RESERVED6[2], SSCGR, PLLI2SCFGR; } RCC_TypeDef;

typedef struct { __IO uint32_t MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFR[2]; } GPIO_TypeDef;

typedef struct { __IO uint32_t SR, DR, BRR, CR1, CR2, CR3, GTPR; } USART_TypeDef;

typedef struct { __IO uint32_t SR, CR1, CR2, SMPR1, SMPR2, JOFR[4], HT, LT,
                 SQR1, SQR2, SQR3, JSQR, JDR[4], DR; } ADC_TypeDef;
typedef struct { __IO uint32_t CSR, CCR, CDR; } ADC_Common_TypeDef;

typedef struct { __IO uint32_t CR, NDTR, PAR, M0AR, M1AR, FCR; } DMA_Stream_TypeDef;
typedef struct { __IO uint32_t LISR, HISR, LIFCR, HIFCR; } DMA_TypeDef;

typedef struct { __IO uint32_t CR1, CR2, SMCR, DIER, SR, EGR, CCMR1, CCMR2, CCER,
                 CNT, PSC, ARR, RCR, CCR[4], BDTR, DCR, DMAR, OR; } TIM_TypeDef;

typedef struct { __IO uint32_t CR1, CR2, OAR1, OAR2, DR, SR1, SR2, CCR, TRISE, FLTR; } I2C_TypeDef;
typedef struct { __IO uint32_t CR1, CR2, SR, DR, CRCPR, RXCRCR, TXCRCR, I2SCFGR, I2SPR; } SPI_TypeDef;
typedef struct { __IO uint32_t KR, PR, RLR, SR; } IWDG_TypeDef;

#define RCC              ((RCC_TypeDef *)(AHB1_BASE + 0x3800UL))
#define GPIOA            ((GPIO_TypeDef *)(AHB1_BASE + 0x0000UL))
#define GPIOB            ((GPIO_TypeDef *)(AHB1_BASE + 0x0400UL))
#define GPIOC            ((GPIO_TypeDef *)(AHB1_BASE + 0x0800UL))
#define GPIOD            ((GPIO_TypeDef *)(AHB1_BASE + 0x0C00UL))
#define GPIOE            ((GPIO_TypeDef *)(AHB1_BASE + 0x1000UL))
#define USART1           ((USART_TypeDef *)(APB2_BASE + 0x1000UL))
#define USART2           ((USART_TypeDef *)(APB1_BASE + 0x4400UL))
#define USART3           ((USART_TypeDef *)(APB1_BASE + 0x4800UL))
#define ADC1             ((ADC_TypeDef *)(APB2_BASE + 0x2000UL))
#define ADC_COMMON       ((ADC_Common_TypeDef *)(APB2_BASE + 0x2300UL))
#define DMA2             ((DMA_TypeDef *)(AHB1_BASE + 0x6400UL))
#define DMA2_Stream0     ((DMA_Stream_TypeDef *)(AHB1_BASE + 0x6410UL))
#define DMA2_Stream5     ((DMA_Stream_TypeDef *)(AHB1_BASE + 0x6490UL))
#define TIM2             ((TIM_TypeDef *)(APB1_BASE + 0x0000UL))
#define TIM3             ((TIM_TypeDef *)(APB1_BASE + 0x0400UL))
#define TIM4             ((TIM_TypeDef *)(APB1_BASE + 0x0800UL))
#define I2C1             ((I2C_TypeDef *)(APB1_BASE + 0x5400UL))
#define SPI1             ((SPI_TypeDef *)(APB2_BASE + 0x3000UL))
#define IWDG             ((IWDG_TypeDef *)(APB1_BASE + 0x3000UL))
#define SCB_VTOR         (*(volatile uint32_t *)0xE000ED08UL)

/* RCC 位 */
#define RCC_AHB1ENR_GPIOAEN   (1UL << 0)
#define RCC_AHB1ENR_GPIOBEN   (1UL << 1)
#define RCC_AHB1ENR_GPIOCEN   (1UL << 2)
#define RCC_AHB1ENR_DMA2EN    (1UL << 22)
#define RCC_APB1ENR_TIM2EN    (1UL << 0)
#define RCC_APB1ENR_TIM3EN    (1UL << 1)
#define RCC_APB1ENR_TIM4EN    (1UL << 2)
#define RCC_APB1ENR_USART2EN  (1UL << 17)
#define RCC_APB1ENR_I2C1EN    (1UL << 21)
#define RCC_APB2ENR_USART1EN  (1UL << 4)
#define RCC_APB2ENR_ADC1EN    (1UL << 8)
#define RCC_APB2ENR_SPI1EN    (1UL << 12)

/* USART CR1 / SR */
#define USART_CR1_UE      (1UL << 13)
#define USART_CR1_RE      (1UL << 2)
#define USART_CR1_TE      (1UL << 3)
#define USART_CR1_RXNEIE  (1UL << 5)
#define USART_CR1_TCIE    (1UL << 6)
#define USART_SR_RXNE     (1UL << 5)
#define USART_SR_TXE      (1UL << 7)
#define USART_SR_TC       (1UL << 6)

/* ADC CR2 / CCR */
#define ADC_CR2_ADON      (1UL << 0)
#define ADC_CR2_CONT      (1UL << 1)
#define ADC_CR2_DMA       (1UL << 8)
#define ADC_CR2_DDS       (1UL << 9)
#define ADC_CR2_EOCS      (1UL << 10)
#define ADC_CR2_EXTEN_RISE (1UL << 28)
#define ADC_CR2_EXTSEL_TIM2_TRGO (2UL << 24)
#define ADC_CR2_SWSTART   (1UL << 30)
#define ADC_CCR_TSVREFE   (1UL << 23)
#define ADC_CCR_ADCPRE_4  (1UL << 16)

/* DMA CR */
#define DMA_CR_EN         (1UL << 0)
#define DMA_CR_HTIE       (1UL << 3)
#define DMA_CR_TCIE       (1UL << 4)
#define DMA_CR_CIRC       (1UL << 8)
#define DMA_CR_DBM        (1UL << 18)
#define DMA_CR_MSIZE_16   (1UL << 13)
#define DMA_CR_PSIZE_16   (1UL << 11)
#define DMA_CR_MINC       (1UL << 10)
#define DMA_CR_CHSEL0     (1UL << 25)

/* TIM */
#define TIM_CR1_CEN       (1UL << 0)
#define TIM_CR1_ARPE      (1UL << 7)
#define TIM_DIER_UIE      (1UL << 0)
#define TIM_SR_UIF        (1UL << 0)
#define TIM_SMCR_MMS_UPDATE (2UL << 4)
#define TIM_CCMR1_OC1M_PWM  (6UL << 4)
#define TIM_CCER_CC1E     (1UL << 0)
#define TIM_EGR_UG        (1UL << 0)

/* IWDG */
#define IWDG_KR_START     0xCCCCUL
#define IWDG_KR_RELOAD    0xAAAAUL
#define IWDG_KR_UNLOCK    0x5555UL

#define HSI_CLK_HZ        16000000UL
#define SYS_CLK_HZ        168000000UL
#define PCLK1_HZ          42000000UL
#define PCLK2_HZ          84000000UL

#endif /* MCU_REGS_H */
