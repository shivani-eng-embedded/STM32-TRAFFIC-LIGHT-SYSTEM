/*
 * stm32f446xx.h
 *
 *  Created on: 08-Aug-2026
 *      Author: shivanipal
 */



#ifndef INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#include <stdint.h>
#define __vo volatile



#define NVIC_ISER0   ((__vo uint32_t*)0xE000E100)
#define NVIC_ISER1   ((__vo uint32_t*)0xE000E104)
#define NVIC_ISER2   ((__vo uint32_t*)0xE000E108)
#define NVIC_ISER3   ((__vo uint32_t*)0xE000E10C)

#define NVIC_ICER0   ((__vo uint32_t*)0xE000E180)
#define NVIC_ICER1   ((__vo uint32_t*)0xE000E184)
#define NVIC_ICER2   ((__vo uint32_t*)0xE000E188)
#define NVIC_ICER3   ((__vo uint32_t*)0xE000E18C)

#define NVIC_PR_BASEADDR ((__vo uint32_t*)0xE000E400)

#define FLASH_BASEADDR      0x08000000U
#define SRAM1_BASEADDR      0x20000000U
#define SRAM2_BASEADDR      0x2001C000U
#define ROM_BASEADDR        0x1FFF0000U

#define PERIPH_BASE         0x40000000U
#define APB1PERIPH_BASE     PERIPH_BASE
#define APB2PERIPH_BASE     0x40010000U
#define AHB1PERIPH_BASE     0x40020000U
#define AHB2PERIPH_BASE     0x50000000U






#define INC_STM32F446XX_H_

#define GPIOA_BASEADDR    (AHB1PERIPH_BASE + 0x0000U)
#define GPIOB_BASEADDR    (AHB1PERIPH_BASE + 0x0400U)
#define GPIOC_BASEADDR    (AHB1PERIPH_BASE + 0x0800U)
#define GPIOD_BASEADDR    (AHB1PERIPH_BASE + 0x0C00U)
#define GPIOE_BASEADDR    (AHB1PERIPH_BASE + 0x1000U)
#define GPIOF_BASEADDR    (AHB1PERIPH_BASE + 0x1400U)
#define GPIOG_BASEADDR    (AHB1PERIPH_BASE + 0x1800U)
#define GPIOH_BASEADDR    (AHB1PERIPH_BASE + 0x1C00U)
#define GPIOI_BASEADDR    (AHB1PERIPH_BASE + 0x2000U)




#define EXTI_BASEADDR  0x40013C00U
#define RCC_BASEADDR (AHB1PERIPH_BASE + 0x3800)
#define SYSCFG_BASEADDR (APB2PERIPH_BASE + 0x3800)





typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];

}GPIO_RegDef_t;

typedef struct
{
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;

    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    uint32_t RESERVED0;

    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;

    uint32_t RESERVED1[2];

    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile uint32_t AHB3ENR;

    uint32_t RESERVED2;

    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;

} RCC_RegDef_t;

#define GPIOA ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB ((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC ((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD ((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE ((GPIO_RegDef_t*)GPIOE_BASEADDR)

#define GPIOF ((GPIO_RegDef_t*)GPIOF_BASEADDR)

#define GPIOG ((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH ((GPIO_RegDef_t*)GPIOH_BASEADDR)
#define GPIOI ((GPIO_RegDef_t*)GPIOI_BASEADDR)
#define RCC   ((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI ((EXTI_RegDef_t*)EXTI_BASEADDR)


#define SYSCFG ((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)
typedef struct
{
    volatile uint32_t MEMRMP;
    volatile uint32_t PMC;
    volatile uint32_t EXTICR[4];
    uint32_t RESERVED1[2];
    volatile uint32_t CMPCR;

}SYSCFG_RegDef_t;


#define GPIOA_PCLK_EN() ( RCC->AHB1ENR |= (1<<0) )
#define GPIOB_PCLK_EN() ( RCC->AHB1ENR |= (1<<1) )
#define GPIOC_PCLK_EN() ( RCC->AHB1ENR |= (1<<2) )
#define GPIOD_PCLK_EN() ( RCC->AHB1ENR |= (1<<3) )
#define GPIOE_PCLK_EN() ( RCC->AHB1ENR |= (1<<4) )
#define GPIOF_PCLK_EN() ( RCC->AHB1ENR |= (1<<4) )
#define GPIOG_PCLK_EN() ( RCC->AHB1ENR |= (1<<4) )
#define GPIOH_PCLK_EN() ( RCC->AHB1ENR |= (1<<4) )
#define GPIOI_PCLK_EN() ( RCC->AHB1ENR |= (1<<4) )



#define SYSCFG_PCLK_EN() (RCC->APB2ENR |= (1 << 14))

#define GPIOA_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<0) )
#define GPIOB_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<1) )
#define GPIOC_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<2) )
#define GPIOD_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<3) )
#define GPIOE_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<4) )
#define GPIOF_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<5) )
#define GPIOG_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<6) )
#define GPIOH_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<7) )
#define GPIOI_PCLK_DI() ( RCC->AHB1ENR &= ~(1<<8) )


#define GPIOA_REG_RESET() do{ RCC->AHB1RSTR |= (1<<0); RCC->AHB1RSTR &= ~(1<<0);}while(0)
#define GPIOB_REG_RESET() do{ RCC->AHB1RSTR |= (1<<1); RCC->AHB1RSTR &= ~(1<<1);}while(0)
#define GPIOC_REG_RESET() do{ RCC->AHB1RSTR |= (1<<2); RCC->AHB1RSTR &= ~(1<<2);}while(0)
#define GPIOD_REG_RESET() do{ RCC->AHB1RSTR |= (1<<3); RCC->AHB1RSTR &= ~(1<<3);}while(0)
#define GPIOE_REG_RESET() do{ RCC->AHB1RSTR |= (1<<4); RCC->AHB1RSTR &= ~(1<<4);}while(0)


#define GPIO_BASEADDR_TO_CODE(x)  ( \
        (x == GPIOA) ? 0 : \
        (x == GPIOB) ? 1 : \
        (x == GPIOC) ? 2 : \
        (x == GPIOD) ? 3 : \
        (x == GPIOE) ? 4 : \
        (x == GPIOF) ? 5 : \
        (x == GPIOG) ? 6 : \
        (x == GPIOH) ? 7 : \
        (x == GPIOI) ? 8 : 0 )

#define IRQ_NO_EXTI0     6
#define IRQ_NO_EXTI1     7
#define IRQ_NO_EXTI2     8
#define IRQ_NO_EXTI3     9
#define IRQ_NO_EXTI4     10
#define IRQ_NO_EXTI9_5     23
#define IRQ_NO_EXTI15_10   40




typedef struct
{
    volatile uint32_t IMR;
    volatile uint32_t EMR;
    volatile uint32_t RTSR;
    volatile uint32_t FTSR;
    volatile uint32_t SWIER;
    volatile uint32_t PR;
}EXTI_RegDef_t;


#define SPI1_BASEADDR      (APB2PERIPH_BASE + 0x3000)
#define SPI2_BASEADDR      (APB1PERIPH_BASE + 0x3800)
#define SPI3_BASEADDR      (APB1PERIPH_BASE + 0x3C00)
#define SPI4_BASEADDR      (APB2PERIPH_BASE + 0x3400)
typedef struct
{
	volatile uint32_t CR1;      /* 0x00 */
	volatile uint32_t CR2;      /* 0x04 */
	volatile uint32_t SR;       /* 0x08 */
	volatile uint32_t DR;       /* 0x0C */
	volatile uint32_t CRCPR;    /* 0x10 */
	volatile uint32_t RXCRCR;   /* 0x14 */
	volatile uint32_t TXCRCR;   /* 0x18 */
	volatile uint32_t I2SCFGR;  /* 0x1C */
	volatile uint32_t I2SPR;    /* 0x20 */

}SPI_RegDef_t;


#define SPI1    ((SPI_RegDef_t *)SPI1_BASEADDR)
#define SPI2    ((SPI_RegDef_t *)SPI2_BASEADDR)
#define SPI3    ((SPI_RegDef_t *)SPI3_BASEADDR)
#define SPI4    ((SPI_RegDef_t *)SPI4_BASEADDR)


#define SPI1_PCLK_EN()    ( RCC->APB2ENR |= (1 << 12) )
#define SPI2_PCLK_EN()    ( RCC->APB1ENR |= (1 << 14) )
#define SPI3_PCLK_EN()    ( RCC->APB1ENR |= (1 << 15) )
#define SPI1_PCLK_DI()    ( RCC->APB2ENR &= ~(1 << 12) )
#define SPI2_PCLK_DI()    ( RCC->APB1ENR &= ~(1 << 14) )
#define SPI3_PCLK_DI()    ( RCC->APB1ENR &= ~(1 << 15) )

#define SPI1_REG_RESET()  do{ (RCC->APB2RSTR |= (1<<12)); (RCC->APB2RSTR &= ~(1<<12)); }while(0)

#define SPI2_REG_RESET()  do{ (RCC->APB1RSTR |= (1<<14)); (RCC->APB1RSTR &= ~(1<<14)); }while(0)

#define SPI3_REG_RESET()  do{ (RCC->APB1RSTR |= (1<<15)); (RCC->APB1RSTR &= ~(1<<15)); }while(0)

#define SPI_CR1_CPHA       0
#define SPI_CR1_CPOL       1
#define SPI_CR1_MSTR       2
#define SPI_CR1_BR         3
#define SPI_CR1_SPE        6
#define SPI_CR1_LSBFIRST   7
#define SPI_CR1_SSI        8
#define SPI_CR1_SSM        9
#define SPI_CR1_RXONLY     10
#define SPI_CR1_DFF        11
#define SPI_CR1_CRCNEXT    12
#define SPI_CR1_CRCEN      13
#define SPI_CR1_BIDIOE     14
#define SPI_CR1_BIDIMODE   15
#define SPI_CR2_RXDMAEN    0
#define SPI_CR2_TXDMAEN    1
#define SPI_CR2_SSOE       2
#define SPI_CR2_FRF        4
#define SPI_CR2_ERRIE      5
#define SPI_CR2_RXNEIE     6
#define SPI_CR2_TXEIE      7


#define SPI_SR_RXNE        0
#define SPI_SR_TXE         1
#define SPI_SR_CHSIDE      2
#define SPI_SR_UDR         3
#define SPI_SR_CRCERR      4
#define SPI_SR_MODF        5
#define SPI_SR_OVR         6
#define SPI_SR_BSY         7
#define SPI_SR_FRE         8
#define I2C_READY          0



#define SPI_TXE_FLAG       (1 << SPI_SR_TXE)
#define SPI_RXNE_FLAG      (1 << SPI_SR_RXNE)
#define SPI_BUSY_FLAG      (1 << SPI_SR_BSY)
#define SPI_OVR_FLAG       (1 << SPI_SR_OVR)

#define ENABLE          1
#define DISABLE         0

#define SET             ENABLE
#define RESET           DISABLE
#define GPIO_PIN_SET    SET
#define GPIO_PIN_RESET  RESET
#define FLAG_SET      1
#define FLAG_RESET    0

//i2c

/************* I2C Peripheral Base Addresses *************/

#define I2C1_BASEADDR    (APB1PERIPH_BASE + 0x5400)
#define I2C2_BASEADDR    (APB1PERIPH_BASE + 0x5800)
#define I2C3_BASEADDR    (APB1PERIPH_BASE + 0x5C00)



#define I2C1   ((I2C_RegDef_t *)I2C1_BASEADDR)
#define I2C2   ((I2C_RegDef_t *)I2C2_BASEADDR)
#define I2C3   ((I2C_RegDef_t *)I2C3_BASEADDR)

typedef struct
{
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t OAR1;
    volatile uint32_t OAR2;
    volatile uint32_t DR;
    volatile uint32_t SR1;
    volatile uint32_t SR2;
    volatile uint32_t CCR;
    volatile uint32_t TRISE;
    volatile uint32_t FLTR;

}I2C_RegDef_t;


#define I2C1_PCLK_EN()    (RCC->APB1ENR |= (1<<21))
#define I2C2_PCLK_EN()    (RCC->APB1ENR |= (1<<22))
#define I2C3_PCLK_EN()    (RCC->APB1ENR |= (1<<23))

#define I2C1_PCLK_DI()    (RCC->APB1ENR &= ~(1<<21))
#define I2C2_PCLK_DI()    (RCC->APB1ENR &= ~(1<<22))
#define I2C3_PCLK_DI()    (RCC->APB1ENR &= ~(1<<23))

#define I2C1_REG_RESET()   do{ (RCC->APB1RSTR |= (1<<21)); (RCC->APB1RSTR &= ~(1<<21)); }while(0)

#define I2C2_REG_RESET()   do{ (RCC->APB1RSTR |= (1<<22)); (RCC->APB1RSTR &= ~(1<<22)); }while(0)

#define I2C3_REG_RESET()   do{ (RCC->APB1RSTR |= (1<<23)); (RCC->APB1RSTR &= ~(1<<23)); }while(0)


#define I2C_CR1_PE            0
#define I2C_CR1_SMBUS         1
#define I2C_CR1_SMBTYPE       3
#define I2C_CR1_ENARP         4
#define I2C_CR1_ENPEC         5
#define I2C_CR1_ENGC          6
#define I2C_CR1_NOSTRETCH     7
#define I2C_CR1_START         8
#define I2C_CR1_STOP          9
#define I2C_CR1_ACK          10
#define I2C_CR1_POS          11
#define I2C_CR1_PEC          12
#define I2C_CR1_ALERT        13
#define I2C_CR1_SWRST        15



#define I2C_CR2_FREQ         0
#define I2C_CR2_ITERREN      8
#define I2C_CR2_ITEVTEN      9
#define I2C_CR2_ITBUFEN      10
#define I2C_CR2_DMAEN        11
#define I2C_CR2_LAST         12

#define I2C_OAR1_ADD0        0
#define I2C_OAR1_ADD71       1
#define I2C_OAR1_ADD98       8
#define I2C_OAR1_ADDMODE     15


#define I2C_SR1_SB          0
#define I2C_SR1_ADDR        1
#define I2C_SR1_BTF         2
#define I2C_SR1_ADD10       3
#define I2C_SR1_STOPF       4
#define I2C_SR1_RXNE        6
#define I2C_SR1_TXE         7
#define I2C_SR1_BERR        8
#define I2C_SR1_ARLO        9
#define I2C_SR1_AF          10
#define I2C_SR1_OVR         11
#define I2C_SR1_TIMEOUT     14

#define I2C_SR2_MSL          0
#define I2C_SR2_BUSY         1
#define I2C_SR2_TRA          2
#define I2C_SR2_GENCALL      4
#define I2C_SR2_SMBDEFAULT   5
#define I2C_SR2_SMBHOST      6
#define I2C_SR2_DUALF        7
#define I2C_SR2_PEC          8
#define I2C_CCR_CCR         0
#define I2C_CCR_DUTY        14
#define I2C_CCR_FS          15


#define I2C_TRISE_TRISE     0

#define I2C_DISABLE      0
#define I2C_ENABLE       1

#define FLAG_RESET       0
#define FLAG_SET         1
#define I2C_ENABLE_SR   SET
#define I2C_DISABLE_SR  RESET

//usart
/* USART Base Addresses */

#define USART1_BASEADDR    (APB2PERIPH_BASE + 0x1000)
#define USART2_BASEADDR    (APB1PERIPH_BASE + 0x4400)
#define USART3_BASEADDR    (APB1PERIPH_BASE + 0x4800)
#define UART4_BASEADDR     (APB1PERIPH_BASE + 0x4C00)
#define UART5_BASEADDR     (APB1PERIPH_BASE + 0x5000)
#define USART6_BASEADDR    (APB2PERIPH_BASE + 0x1400)

#define USART1    ((USART_RegDef_t *)USART1_BASEADDR)
#define USART2    ((USART_RegDef_t *)USART2_BASEADDR)
#define USART3    ((USART_RegDef_t *)USART3_BASEADDR)
#define UART4     ((USART_RegDef_t *)UART4_BASEADDR)
#define UART5     ((USART_RegDef_t *)UART5_BASEADDR)
#define USART6    ((USART_RegDef_t *)USART6_BASEADDR)
/*
 * USART Register Definition Structure
 */

typedef struct
{
    volatile uint32_t SR;      /* Offset: 0x00 - Status Register */

    volatile uint32_t DR;      /* Offset: 0x04 - Data Register */

    volatile uint32_t BRR;     /* Offset: 0x08 - Baud Rate Register */

    volatile uint32_t CR1;     /* Offset: 0x0C - Control Register 1 */

    volatile uint32_t CR2;     /* Offset: 0x10 - Control Register 2 */

    volatile uint32_t CR3;     /* Offset: 0x14 - Control Register 3 */

    volatile uint32_t GTPR;    /* Offset: 0x18 - Guard Time & Prescaler Register */

}USART_RegDef_t;

#define USART_SR_PE          0
#define USART_SR_FE          1
#define USART_SR_NE          2
#define USART_SR_ORE         3
#define USART_SR_IDLE        4
#define USART_SR_RXNE        5
#define USART_SR_TC          6
#define USART_SR_TXE         7
#define USART_SR_LBD         8
#define USART_SR_CTS         9

#define USART_DR_DR          0


#define USART_BRR_DIV_Fraction    0
#define USART_BRR_DIV_Mantissa    4






#define USART_CR1_SBK        0
#define USART_CR1_RWU        1
#define USART_CR1_RE         2
#define USART_CR1_TE         3
#define USART_CR1_IDLEIE     4
#define USART_CR1_RXNEIE     5
#define USART_CR1_TCIE       6
#define USART_CR1_TXEIE      7
#define USART_CR1_PEIE       8
#define USART_CR1_PS         9
#define USART_CR1_PCE        10
#define USART_CR1_WAKE       11
#define USART_CR1_M          12
#define USART_CR1_UE         13
#define USART_CR1_OVER8      15


#define USART_CR2_ADD        0
#define USART_CR2_LBDL       5
#define USART_CR2_LBDIE      6
#define USART_CR2_LBCL       8
#define USART_CR2_CPHA       9
#define USART_CR2_CPOL       10
#define USART_CR2_CLKEN      11
#define USART_CR2_STOP       12
#define USART_CR2_LINEN      14

#define USART_CR3_EIE        0
#define USART_CR3_IREN       1
#define USART_CR3_IRLP       2
#define USART_CR3_HDSEL      3
#define USART_CR3_NACK       4
#define USART_CR3_SCEN       5
#define USART_CR3_DMAR       6
#define USART_CR3_DMAT       7
#define USART_CR3_RTSE       8
#define USART_CR3_CTSE       9
#define USART_CR3_CTSIE      10
#define USART_CR3_ONEBIT     11



#define USART_GTPR_PSC       0
#define USART_GTPR_GT        8

#define USART1_PCLK_EN()    (RCC->APB2ENR |= (1 << 4))
#define USART6_PCLK_EN()    (RCC->APB2ENR |= (1 << 5))

#define USART2_PCLK_EN()    (RCC->APB1ENR |= (1 << 17))
#define USART3_PCLK_EN()    (RCC->APB1ENR |= (1 << 18))
#define UART4_PCLK_EN()     (RCC->APB1ENR |= (1 << 19))
#define UART5_PCLK_EN()     (RCC->APB1ENR |= (1 << 20))



#define USART1_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 4))
#define USART6_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 5))

#define USART2_PCLK_DI()    (RCC->APB1ENR &= ~(1 << 17))
#define USART3_PCLK_DI()    (RCC->APB1ENR &= ~(1 << 18))
#define UART4_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 19))
#define UART5_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 20))

#define USART1_REG_RESET()  do{ (RCC->APB2RSTR |= (1 << 4)); (RCC->APB2RSTR &= ~(1 << 4)); }while(0)

#define USART2_REG_RESET()  do{ (RCC->APB1RSTR |= (1 << 17)); (RCC->APB1RSTR &= ~(1 << 17)); }while(0)

#define USART3_REG_RESET()  do{ (RCC->APB1RSTR |= (1 << 18)); (RCC->APB1RSTR &= ~(1 << 18)); }while(0)

#define UART4_REG_RESET()   do{ (RCC->APB1RSTR |= (1 << 19)); (RCC->APB1RSTR &= ~(1 << 19)); }while(0)

#define UART5_REG_RESET()   do{ (RCC->APB1RSTR |= (1 << 20)); (RCC->APB1RSTR &= ~(1 << 20)); }while(0)

#define USART6_REG_RESET()  do{ (RCC->APB2RSTR |= (1 << 5)); (RCC->APB2RSTR &= ~(1 << 5)); }while(0)

uint32_t RCC_GetPCLK1Value(void);
uint32_t RCC_GetPCLK2Value(void);
uint32_t RCC_GetPLLOutputClock(void);

#define NO_PR_BITS_IMPLEMENTED    4




#define TIM1_BASEADDR    (APB2PERIPH_BASE + 0x0000U)
#define TIM2_BASEADDR    (APB1PERIPH_BASE + 0x0000U)
#define TIM3_BASEADDR    (APB1PERIPH_BASE + 0x0400U)
#define TIM4_BASEADDR    (APB1PERIPH_BASE + 0x0800U)
#define TIM5_BASEADDR    (APB1PERIPH_BASE + 0x0C00U)

typedef struct
{
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    volatile uint32_t RCR;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    volatile uint32_t BDTR;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;

}TIM_RegDef_t;


#define TIM1    ((TIM_RegDef_t *)TIM1_BASEADDR)
#define TIM2    ((TIM_RegDef_t *)TIM2_BASEADDR)
#define TIM3    ((TIM_RegDef_t *)TIM3_BASEADDR)
#define TIM4    ((TIM_RegDef_t *)TIM4_BASEADDR)
#define TIM5    ((TIM_RegDef_t *)TIM5_BASEADDR)


#define TIM2_PCLK_EN()     (RCC->APB1ENR |= (1 << 0))
#define TIM3_PCLK_EN()     (RCC->APB1ENR |= (1 << 1))
#define TIM4_PCLK_EN()     (RCC->APB1ENR |= (1 << 2))
#define TIM5_PCLK_EN()     (RCC->APB1ENR |= (1 << 3))

#define TIM1_PCLK_EN()     (RCC->APB2ENR |= (1 << 0))



#define TIM2_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 0))
#define TIM3_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 1))
#define TIM4_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 2))
#define TIM5_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 3))

#define TIM1_PCLK_DI()     (RCC->APB2ENR &= ~(1 << 0))



#define ADC1_BASEADDR     0x40012000U

typedef struct
{
    volatile uint32_t SR;        // 0x00
    volatile uint32_t CR1;       // 0x04
    volatile uint32_t CR2;       // 0x08
    volatile uint32_t SMPR1;     // 0x0C
    volatile uint32_t SMPR2;     // 0x10
    volatile uint32_t JOFR1;     // 0x14
    volatile uint32_t JOFR2;     // 0x18
    volatile uint32_t JOFR3;     // 0x1C
    volatile uint32_t JOFR4;     // 0x20
    volatile uint32_t HTR;       // 0x24
    volatile uint32_t LTR;       // 0x28
    volatile uint32_t SQR1;      // 0x2C
    volatile uint32_t SQR2;      // 0x30
    volatile uint32_t SQR3;      // 0x34
    volatile uint32_t JSQR;      // 0x38
    volatile uint32_t JDR1;      // 0x3C
    volatile uint32_t JDR2;      // 0x40
    volatile uint32_t JDR3;      // 0x44
    volatile uint32_t JDR4;      // 0x48
    volatile uint32_t DR;        // 0x4C
}ADC_RegDef_t;

#define ADC1 ((ADC_RegDef_t *)ADC1_BASEADDR)

#define ADC1_PCLK_EN()   (RCC->APB2ENR |= (1 << 8))



#define ADC1_PCLK_DI()   (RCC->APB2ENR &= ~(1 << 8))










#endif


