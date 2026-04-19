/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */

#ifndef INC_STM32F4XX_H_
#define INC_STM32F4XX_H_

#include <stdint.h>
#include <stddef.h>
#define _vo volatile


/**************************Processor specific details***************************/
/*
 * ARM Cortex M4 processor NVIC ISERx(Interrupt set) register addresses
 */
#define NVIC_ISER0    ((_vo uint32_t *)0xE000E100)
#define NVIC_ISER1    ((_vo uint32_t *)0xE000E104)
#define NVIC_ISER2    ((_vo uint32_t *)0xE000E108)
#define NVIC_ISER3    ((_vo uint32_t *)0xE000E10C)


/*
 * ARM Cortex M4 processor NVIC ISCERx(Interrupt clear) register addresses
 */
#define NVIC_ICER0    ((_vo uint32_t *)0XE000E180)
#define NVIC_ICER1    ((_vo uint32_t *)0XE000E184)
#define NVIC_ICER2    ((_vo uint32_t *)0XE000E188)
#define NVIC_ICER3    ((_vo uint32_t *)0XE000E18C)



/*
 * Interrupt Priority register
 */
#define NVIC_PR_BASE_ADDR  ((_vo uint32_t *)0xE000E400)


/*
 * No of priority bits implemented is 4
 */
#define NO_PR_BITS_IMPLEMENTED     4




/*
 *
 *  base addresses of FLASH and SRAM memories
*/
//U - Typecasting it to unsigned number
#define FLASH_BASEADDR          0X08000000U
#define SRAM1_BASEADDR          0X20000000U         //96KB
#define ROM                     0x1FFF0000U
#define SRAM                    SRAM1_BASEADDR


/*
 * AHBX and APBX Bus Peripheral bus addresses
 */
#define PERIPH_BASEADDR             0x40000000U
#define APB1PERIPH_BASEADDR         PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR         0x40010000U
#define AHB1PERIPH_BASEADDR         0x40020000U
#define AHB2PERIPH_BASEADDR         0x50000000U
#define RCC_BASEADDR                0x40023800U
#define SYSCFG_BASEADDR             0x40013800U


/*
 * Base Addresses of peripherals which are hanging on AHB1 bus
 * TODO : Complete for all other peripherals
 */
#define GPIOA_BASEADDR              (AHB1PERIPH_BASEADDR + 0X0000)
#define GPIOB_BASEADDR              (AHB1PERIPH_BASEADDR + 0X0400)
#define GPIOC_BASEADDR              (AHB1PERIPH_BASEADDR + 0X0800)
#define GPIOD_BASEADDR              (AHB1PERIPH_BASEADDR + 0X0C00)
#define GPIOE_BASEADDR              (AHB1PERIPH_BASEADDR + 0X1000)
#define GPIOH_BASEADDR              (AHB1PERIPH_BASEADDR + 0X1C00)

/*
 * Base Addresses of peripherals which are hanging on APB1 bus
 * TODO : Complete for all other peripherals
 */
#define  I2C1_BASEADDR              (APB1PERIPH_BASEADDR + 0X5400)
#define  I2C2_BASEADDR              (APB1PERIPH_BASEADDR + 0X5800)
#define  I2C3_BASEADDR              (APB1PERIPH_BASEADDR + 0X5C00)


#define  SPI2_BASEADDR              (APB1PERIPH_BASEADDR + 0X3800)
#define  SPI3_BASEADDR              (APB1PERIPH_BASEADDR + 0X3C00)

#define  USART1_BASEADDR            (APB2PERIPH_BASEADDR + 0X1000)
#define  USART2_BASEADDR            (APB1PERIPH_BASEADDR + 0X4400)
#define  USART6_BASEADDR            (APB2PERIPH_BASEADDR + 0X1400)

/*
 * Base Addresses of peripherals which are hanging on APB2 bus
 * TODO : Complete for all other peripherals
 */
#define  SPI1_BASEADDR              (APB2PERIPH_BASEADDR + 0X3000)
#define  SPI4_BASEADDR              (APB2PERIPH_BASEADDR + 0X3400)

#define  EXTI_BASEADDR              (APB2PERIPH_BASEADDR + 0X3C00)

#define  USART1_BASEADDR            (APB2PERIPH_BASEADDR + 0X1000)
#define  USART6_BASEADDR            (APB2PERIPH_BASEADDR + 0X1400)




/*************************Peripheral Register Definition Structures*****************************/

typedef struct{
	_vo uint32_t MODER;
	_vo uint32_t OTYPER;
	_vo uint32_t OSPEEDR;
	_vo uint32_t PUPDR;
	_vo uint32_t IDR;
	_vo uint32_t ODR;
	_vo uint32_t BSRR;
	_vo uint32_t LCKR;
	_vo uint32_t AFR[2];
}GPIO_RegDef_t;


/*RCC Register definition*/
typedef struct
{
	_vo uint32_t CR;
	_vo uint32_t PLLCFGR;
	_vo uint32_t CFGR;
	_vo uint32_t CIR;
	_vo uint32_t AHB1RSTR;
	_vo uint32_t AHB2RSTR;
	uint32_t RESERVED0;
	uint32_t RESERVED1;
	_vo uint32_t APB1RSTR;
	_vo uint32_t APB2RSTR;
	uint32_t RESERVED2;
	uint32_t RESERVED3;
	_vo uint32_t AHB1ENR;
	_vo uint32_t AHB2ENR;
	uint32_t RESERVED4;
	uint32_t RESERVED5;
	_vo uint32_t APB1ENR;
	_vo uint32_t APB2ENR;
	uint32_t RESERVED6;
	uint32_t RESERVED7;
	_vo uint32_t AHB1LPENR;
	_vo uint32_t AHB2LPENR;
	uint32_t RESERVED8;
	uint32_t RESERVED9;
	_vo uint32_t APB1LPENR;
	_vo uint32_t APB2LPENR;
	uint32_t RESERVED10;
	uint32_t RESERVED11;
	_vo uint32_t BDCR;
	_vo uint32_t CSR;
    uint32_t RESERVED12;
    uint32_t RESERVED13;
	_vo uint32_t SSCGR;
	_vo uint32_t PLLI2SCFGR;
	uint32_t RESERVED14;
	_vo uint32_t DCKCFGR;
}RCC_RegDef_t;


typedef struct{
	_vo uint32_t IMR;
	_vo uint32_t EMR;
	_vo uint32_t RTSR;
	_vo uint32_t FTSR;
	_vo uint32_t SWIER;
	_vo uint32_t PR;
}EXTI_RegDef_t;




typedef struct{
    _vo uint32_t MEMRMP ;
    _vo uint32_t PMC ;
    _vo uint32_t EXTICR[4];
    uint32_t RESERVED[2];
    _vo uint32_t CMPCR ;
}SYSCFG_RegDef_t;


typedef struct{
	_vo uint32_t CR1;
	_vo uint32_t CR2;
	_vo uint32_t SR;
	_vo uint32_t DR;
	_vo uint32_t CRCPR;
	_vo uint32_t RXCRCR;
	_vo uint32_t TXCRCR;
	_vo uint32_t I2SCFGR;
	_vo uint32_t I2SPR;
}SPI_RegDef_t;

typedef struct{
	_vo uint32_t CR1;
	_vo uint32_t CR2;
	_vo uint32_t OAR1;
	_vo uint32_t OAR2;
	_vo uint32_t DR;
	_vo uint32_t SR1;
	_vo uint32_t SR2;
	_vo uint32_t CCR;
	_vo uint32_t TRISE;
	_vo uint32_t FLTR;
}I2C_RegDef_t;


typedef struct{
	_vo uint32_t SR ;
	_vo uint32_t DR;
	_vo uint32_t BRR;
	_vo uint32_t CR1;
	_vo uint32_t CR2;
	_vo uint32_t CR3;
	_vo uint32_t GTPR;
}USART_RegDef_t;



#define GPIOA       ((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB       ((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC       ((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD       ((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE       ((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOH       ((GPIO_RegDef_t*)GPIOH_BASEADDR)
#define RCC         ((RCC_RegDef_t *)RCC_BASEADDR)
#define EXTI        ((EXTI_RegDef_t *)EXTI_BASEADDR)
#define SYSCFG      ((SYSCFG_RegDef_t *)SYSCFG_BASEADDR)
//Example : GPIO_RegDef_t *pGPIOA = GPIOA





/*
 * SPI_Peripheral Base Addresses Macros
 */
#define SPI1        ((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2        ((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3        ((SPI_RegDef_t*)SPI3_BASEADDR)
#define SPI4        ((SPI_RegDef_t*)SPI4_BASEADDR)

/*
 * I2C Peripheral Base Addresses Macros
 */
#define I2C1        ((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2        ((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3        ((I2C_RegDef_t*)I2C3_BASEADDR)

/*
 * USART Peripheral Base Address Macros
 */
#define USART1      ((USART_RegDef_t *)USART1_BASEADDR)
#define USART2      ((USART_RegDef_t *)USART2_BASEADDR)
#define USART6      ((USART_RegDef_t *)USART6_BASEADDR)

//#define USART3
//#define USART4


/*
   GPIO Clock Enable MACROS - enables clock for particular GPIOx
 */
#define GPIOA_PCLK_EN()    (RCC->AHB1ENR |= (1<<0))
#define GPIOB_PCLK_EN()    (RCC->AHB1ENR |= (1<<1))
#define GPIOC_PCLK_EN()    (RCC->AHB1ENR |= (1<<2))
#define GPIOD_PCLK_EN()    (RCC->AHB1ENR |= (1<<3))
#define GPIOE_PCLK_EN()    (RCC->AHB1ENR |= (1<<4))
#define GPIOH_PCLK_EN()    (RCC->AHB1ENR |= (1<<7))

/*
   I2Cx Clock Enable MACROS - enables clock for particular I2Cx
*/
#define I2C1_PCLK_EN()     (RCC->APB1ENR |= (1<<21))
#define I2C2_PCLK_EN()     (RCC->APB1ENR |= (1<<22))
#define I2C3_PCLK_EN()     (RCC->APB1ENR |= (1<<23))

/*
   SPIx Clock Enable MACROS - enables clock for particular SPIx
 */
#define SPI1_PCLK_EN()     (RCC->APB2ENR |= (1<<12))
#define SPI2_PCLK_EN()     (RCC->APB1ENR |= (1<<14))
#define SPI3_PCLK_EN()     (RCC->APB1ENR |= (1<<15))

/*
   USARTx Clock Enable MACROS - enables clock for particular USARTx
 */
#define USART1_PCLK_EN()     (RCC->APB2ENR |= (1<<4))
#define USART2_PCLK_EN()     (RCC->APB1ENR |= (1<<17))
#define USART6_PCLK_EN()     (RCC->APB2ENR |= (1<<5))


/*
   SYSCFG Clock Enable MACROS - enables clock for particular SYSCFG
 */
#define SYSCFG_PCLK_EN()     (RCC->APB2ENR |= (1<<14))




/*
 * To reset registers and De-Init GPIOs'
 */
#define GPIOA_REG_RESET()   do{(RCC->APB1RSTR |= (1<<0)); (RCC->APB1RSTR &= ~(1<<0)); }while(0)
#define GPIOB_REG_RESET()   do{(RCC->APB1RSTR |= (1<<1)); (RCC->APB1RSTR &= ~(1<<1)); }while(0)
#define GPIOC_REG_RESET()   do{(RCC->APB1RSTR |= (1<<2)); (RCC->APB1RSTR &= ~(1<<2)); }while(0)
#define GPIOD_REG_RESET()   do{(RCC->APB1RSTR |= (1<<3)); (RCC->APB1RSTR &= ~(1<<3)); }while(0)
#define GPIOE_REG_RESET()   do{(RCC->APB1RSTR |= (1<<4)); (RCC->APB1RSTR &= ~(1<<4)); }while(0)
#define GPIOH_REG_RESET()   do{(RCC->APB1RSTR |= (1<<7)); (RCC->APB1RSTR &= ~(1<<7)); }while(0)


/*
 * To reset registers and De-Init USARTs'
 */
#define USART1_REG_RESET()   do{(RCC->APB2RSTR |= (1<<4)); (RCC->APB2RSTR &= ~(1<<4)); }while(0)
#define USART6_REG_RESET()   do{(RCC->APB2RSTR |= (1<<6)); (RCC->APB2RSTR &= ~(1<<6)); }while(0)
#define USART2_REG_RESET()   do{(RCC->APB1RSTR |= (1<<17)); (RCC->APB1RSTR &= ~(1<<17)); }while(0)


/*
 * To reset registers and De-Init SPIs'
 */
#define SPI1_REG_RESET()   do{(RCC->APB2RSTR |= (1<<12)); (RCC->APB2RSTR &= ~(1<<12)); }while(0)
#define SPI2_REG_RESET()   do{(RCC->APB1RSTR |= (1<<14)); (RCC->APB1RSTR &= ~(1<<14)); }while(0)
#define SPI3_REG_RESET()   do{(RCC->APB1RSTR |= (1<<15)); (RCC->APB1RSTR &= ~(1<<15)); }while(0)
#define SPI4_REG_RESET()   do{(RCC->APB2RSTR |= (1<<13)); (RCC->APB2RSTR &= ~(1<<13)); }while(0)


/*
 * To reset registers and De-Init I2C's
 */
#define I2C1_REG_RESET()   do{(RCC->APB1RSTR |= (1<<21)); (RCC->APB1RSTR &= ~(1<<21)); }while(0)
#define I2C2_REG_RESET()   do{(RCC->APB1RSTR |= (1<<22)); (RCC->APB1RSTR &= ~(1<<22)); }while(0)
#define I2C3_REG_RESET()   do{(RCC->APB1RSTR |= (1<<23)); (RCC->APB1RSTR &= ~(1<<23)); }while(0)



#define GPIO_BASEADDR_TO_CODE(x) ((x==GPIOA) ? 0 : \
		                          (x==GPIOB) ? 1 : \
		                          (x==GPIOC) ? 2 : \
		                          (x==GPIOD) ? 3 : \
		                          (x==GPIOE) ? 4 : \
		                          (x==GPIOH) ? 7 : 0 )

/*PERIPHERAL CLOCK DISABLE MACROS*/

/*
   GPIO Clock Disable MACROS - Disables clock for particular GPIOx
 */
#define GPIOA_PCLK_DIS()    (RCC->AHB1ENR &= ~(1<<0))
#define GPIOB_PCLK_DIS()    (RCC->AHB1ENR &= ~(1<<1))
#define GPIOC_PCLK_DIS()    (RCC->AHB1ENR &= ~(1<<2))
#define GPIOD_PCLK_DIS()    (RCC->AHB1ENR &= ~(1<<3))
#define GPIOE_PCLK_DIS()    (RCC->AHB1ENR &= ~(1<<4))
#define GPIOH_PCLK_DIS()    (RCC->AHB1ENR &= ~(1<<7))


/*
   I2Cx Clock Disable MACROS - Disables clock for particular I2Cx
*/
#define I2C1_PCLK_DIS()     (RCC->APB1ENR &= ~(1<<21))
#define I2C2_PCLK_DIS()     (RCC->APB1ENR &= ~(1<<22))
#define I2C3_PCLK_DIS()     (RCC->APB1ENR &= ~(1<<23))


/*
   SPIx Clock Disable MACROS - Disables clock for particular SPIx
 */
#define SPI1_PCLK_DIS()     (RCC->APB2ENR &= ~(1<<12))
#define SPI2_PCLK_DIS()     (RCC->APB1ENR &= ~(1<<14))
#define SPI3_PCLK_DIS()     (RCC->APB1ENR &= ~(1<<15))


/*
   USARTx Clock Disable MACROS - disables clock for particular USARTx
 */
#define USART1_PCLK_DIS()     (RCC->APB2ENR &= ~(1<<4))
#define USART2_PCLK_DIS()     (RCC->APB1ENR &= ~(1<<17))
#define USART6_PCLK_DIS()     (RCC->APB2ENR &= ~(1<<5))

/*
   SYSCFG Clock Disable MACROS - disables clock for particular SYSCFG
 */
#define SYSCFG_PCLK_DIS()     (RCC->APB2ENR &= ~(1<<14))


/*
 * EXTI IRQ numbers macros
 */
#define IRQ_NO_EXTI0       6
#define IRQ_NO_EXTI1       7
#define IRQ_NO_EXTI2       8
#define IRQ_NO_EXTI3       9
#define IRQ_NO_EXTI4       10
#define IRQ_NO_EXTI9_5     23
#define IRQ_NO_EXTI10_15   40


/*
 *SPI IRQ numbers Macros
 */
#define IRQ_NO_SPI1        35
#define IRQ_NO_SPI2        36
#define IRQ_NO_SPI3        51
#define IRQ_NO_SPI4        84


/*
 * I2C IRQ numbers Macros
 */
#define IRQ_NO_I2C1_EV     31
#define IRQ_NO_I2C1_ER     32
#define IRQ_NO_I2C2_EV     33
#define IRQ_NO_I2C2_ER     34
#define IRQ_NO_I2C3_EV     72
#define IRQ_NO_I2C3_ER     73



#include "stm32f4xx_gpio_driver.h"
#include "stm32f4xx_spi_driver.h"
#include "stm32f4xx_i2c_driver.h"
#include "stm32f4xx_USART_driver.h"
#include "stm32f4xx_rcc_driver.h"


/*
 * some generic macros
 */
#define ENABLE              1
#define DISABLE             0
#define SET            ENABLE
#define RESET          DISABLE
#define GPIO_PIN_SET   SET
#define GPIO_PIN_RESET RESET
#define FLAG_RESET     RESET
#define FLAG_SET       SET
#endif  /* INC_STM32F4XX_H_ */
