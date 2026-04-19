/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */

#ifndef INC_STM32F4XX_GPIO_DRIVER_H_
#define INC_STM32F4XX_GPIO_DRIVER_H_

#include "stm32f4xx.h"


typedef struct
{
	uint8_t GPIO_PinNumber;        //<possible value from @GPIO_PIN_NUMBER>
	uint8_t GPIO_PinMode;          //<possible value from @GPIO_PIN_MODE>
	uint8_t GPIO_PinSpeed;         //<possible value from @GPIO_PIN_SPEED>
	uint8_t GPIO_PinPuPdControl;   //<possible value from @GPIO_PIN_PUPDNCTL>
	uint8_t GPIO_PinOPType;        //<possible value from @GPIO_PIN_OTYPE>
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;


/*   This is a handle structure for GPIO pin    */
typedef struct
{
	GPIO_RegDef_t    *pGPIOx;            //this holds the base addr of GPIO port to which the pin belongs to
	GPIO_PinConfig_t GPIO_PinConfig;     //this holds GPIO pin configuration settings
}GPIO_Handle_t;


/*
 * @GPIO_PIN_NUMBERS
 * GPIO Pin Numbers
 */
#define GPIO_PIN_NO_0      0
#define GPIO_PIN_NO_1      1
#define GPIO_PIN_NO_2      2
#define GPIO_PIN_NO_3      3
#define GPIO_PIN_NO_4      4
#define GPIO_PIN_NO_5      5
#define GPIO_PIN_NO_6      6
#define GPIO_PIN_NO_7      7
#define GPIO_PIN_NO_8      8
#define GPIO_PIN_NO_9      9
#define GPIO_PIN_NO_10     10
#define GPIO_PIN_NO_11     11
#define GPIO_PIN_NO_12     12
#define GPIO_PIN_NO_13     13
#define GPIO_PIN_NO_14     14
#define GPIO_PIN_NO_15     15

/*
 * @GPIO_PIN_MODE
 * GPIO Pin Possible modes
 */
#define GPIO_MODE_IN       0
#define GPIO_MODE_OUT      1
#define GPIO_MODE_ALTFUN   2
#define GPIO_MODE_ANALOG   3


/*
 * If the pin is in input mode it can be set to interrupt mode detecting the falling edge
 * and rising edge
 */
#define GPIO_MODE_IT_FT    4          //falling edge interrupt mode
#define GPIO_MODE_IT_RT    5          //rising edge interrupt mode
#define GPIO_MODE_IT_RFT   6          //rising and falling edge interrupt mode


/*@GPIO_PIN_OTYPE
 *Output type macros - push-pull and open drain type
*/
#define GPIO_OP_TYPE_PP    0
#define GPIO_OP_TYPE_OD    1


/*
 * @GPIO_PIN_SPEED
 * GPIO Pin Possible Output Speeds
 */
#define GPIO_SPEED_LOW     0
#define GPIO_SPEED_MEDIUM  1
#define GPIO_SPEED_FAST    2
#define GPIO_SPEED_HIGH    3

/*@GPIO_PIN_PUPDNCTL
 * GPIO pin pull-up and pull-down configuration
 */
#define GPIO_NO_PUPD       0
#define GPIO_PIN_PU            1
#define GPIO_PIN_PD            2



/********************API SUPPORTED BY THIS DRIVER**********************/


/*
 * Init and DeInit
 */
void GPIO_init(GPIO_Handle_t *pGPIOHandle);

/*
 * we can do reset of GPIO register by using the RESET registers for particular connected BUS
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/*
 * Clock Control
 */
void GPIO_PeriClockContol(GPIO_RegDef_t *pGPIOx , uint8_t EnorDi);



/*
 * Data read and write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber,uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);



/*
 * IRQ Configuration and Handling
 */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);


#endif /* INC_STM32F4XX_GPIO_DRIVER_H_ */
