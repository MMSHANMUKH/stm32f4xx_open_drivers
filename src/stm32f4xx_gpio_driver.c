/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */


#include "stm32f4xx_gpio_driver.h"
#include "stm32f4xx.h"
#include <stdint.h>

/*
 * Init and DeInit
 */
void GPIO_init(GPIO_Handle_t *pGPIOHandle)
{
	uint32_t temp = 0;
    //enable the peripheral clock

	GPIO_PeriClockContol(pGPIOHandle->pGPIOx, ENABLE);


	//1. Configure mode
    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
    {
    	//this is for non-interrupt mode
    	temp = ( pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
        pGPIOHandle->pGPIOx->MODER &= ~(0X3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);   //clearing
    	pGPIOHandle->pGPIOx->MODER = temp;                                                    //setting
    }
    else
    {
    	//this is for interrupt mode
    	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
    	{
    		//1.configure the FTSR(falling trigger selection register)
            EXTI->FTSR |= 	(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
            //clear the corresponding RTSR bit
    	    EXTI->RTSR &=  ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    	}
    	else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
    	{
    		//1.configure the FTSR(falling trigger selection register)
    		EXTI->RTSR |= 	(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    	    //clear the corresponding RTSR bit
    		EXTI->FTSR &=  ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    	}
    	else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT)
    	{
    		//1.configure the FTSR(falling trigger selection register)
    		EXTI->RTSR |= 	(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    	    //clear the corresponding RTSR bit
    		EXTI->FTSR |=   (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    	}

    	//2.configure the GPIO port selection in SYSCFG_EXTICR
    	uint8_t temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/4 ;
    	uint8_t temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%4 ;
    	uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
    	SYSCFG_PCLK_EN();
    	SYSCFG->EXTICR[temp1] = portcode << (temp2*4);


    	//3.enable interrupt delivery using IMR (interrupt mask register)
        EXTI -> IMR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    }

    temp =0;


    //2. Configure speed
    temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed  << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    pGPIOHandle->pGPIOx->OSPEEDR &= ~(0X3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    pGPIOHandle->pGPIOx->OSPEEDR = temp;
    temp = 0;


    //3. Configure pull-up/down
    temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl <<(2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    pGPIOHandle->pGPIOx->PUPDR &= ~(0X3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    pGPIOHandle->pGPIOx->PUPDR = temp;
    temp =0;


    //4. Configure output type
    temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType  << (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    pGPIOHandle->pGPIOx->OTYPER &= ~(0X1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
    pGPIOHandle->pGPIOx->OTYPER = temp;
    temp =0;


	//5. Configure alternate functionality
    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFUN)
    {
    	//configure the alternate function register
    	uint8_t temp1,temp2;
    	temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/8;
    	temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%8;
    	pGPIOHandle->pGPIOx->AFR[temp1] = (0xF << (4*temp2));
    	pGPIOHandle->pGPIOx->AFR[temp1] = (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4*temp2));

    }
}

/*
 * we can do reset of GPIO register by using the RESET registers for particular connected BUS
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
	//respective reset registers will be present connected to bus ex: RCC_AHB1RSTR
	//this will reset all registers
			if(pGPIOx == GPIOA)
			{
				GPIOA_REG_RESET();
			}
			else if(pGPIOx == GPIOB)
			{
				GPIOB_REG_RESET();
			}
			else if(pGPIOx == GPIOC)
			{
				GPIOC_REG_RESET();
			}
			else if(pGPIOx == GPIOD)
			{
				GPIOD_REG_RESET();
			}
			else if(pGPIOx == GPIOE)
			{
				GPIOE_REG_RESET();
			}
			else if(pGPIOx == GPIOH)
			{
				GPIOH_REG_RESET();
			}
}

/*
 * Clock Control
 */
void GPIO_PeriClockContol(GPIO_RegDef_t *pGPIOx , uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
	}
	else
{
	   if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_DIS();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_DIS();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_DIS();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_DIS();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_DIS();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_DIS();
		}
	}
}



/*
 * Data read and write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 	1);
	return value;
}
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	return ((uint16_t)pGPIOx->IDR);
}
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber,uint8_t value)
{
	if(value == GPIO_PIN_SET)
	{
		//write 1 to pin number
		pGPIOx->ODR |= (1<<PinNumber);
	}
	else
	{
		//write 0 to pin number
		pGPIOx->ODR &= ~(1<<PinNumber);
	}
}
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,uint16_t value)
{
	//write data to output data register
	pGPIOx->ODR = value;
}
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	pGPIOx->ODR ^= (1<<PinNumber);
}



/*
 * IRQ Configuration and Handling
 */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		//To enable IRQ number for particular interrupt
		if( IRQNumber <= 31)
		{
			//ISER0 register(Interrupt Set Enable Register)
			*NVIC_ISER0 |= (1<<IRQNumber);
		}
		else if(IRQNumber > 31 && IRQNumber < 64)
		{
			//ISER1 register(Interrupt Set Enable Register)
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			//ISER2 register(Interrupt Set Enable Register)
			*NVIC_ISER2 |= (1 << (IRQNumber % 64));
		}
	}
	else
	{
		//To disable IRQ number for particular interrupt
		if( IRQNumber <= 31)
	    {
			//ICER0 register(Interrupt clear Enable Register)
			*NVIC_ICER0 |= (1<<IRQNumber);
		}
		else if(IRQNumber > 3 && IRQNumber < 64)
		{
			//ICER1 register(Interrupt clear Enable Register)
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber <96)
		{
			//ICSER2 register(Interrupt clear Enable Register)
			*NVIC_ICER2 |= (1 << (IRQNumber % 64));
		}
	}
}
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	//to set the priority for interrupt

	//1.first lets find out interrupt priority register
	uint8_t iprx = IRQNumber/4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8*iprx_section)+( 8 - NO_PR_BITS_IMPLEMENTED);

    //CHECK
    *(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}
void GPIO_IRQHandling(uint8_t PinNumber)
{
	//CLEAR THE EXTI PENDING REGISTER CORRESPONDING TO PIN NUMBER
	if(EXTI->PR & (1<<PinNumber))
	{
		//clear
		EXTI->PR |= (1<<PinNumber);
	}
}
