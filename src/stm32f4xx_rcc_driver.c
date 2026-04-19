/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */


#include "stm32f4xx.h"


uint16_t AHB_PreScaler[9] = {2,4,8,16,32,64,128,256,512};
uint16_t APB1_PreScaler[4] = {2,4,8,16};
uint16_t APB2_PreScaler[4] = {2,4,8,16};

uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t SystemClk,pclk1;
	uint8_t temp,ahbp,apb1p;
	uint8_t clksrc = ((RCC->CFGR >> 2) & 0X3);
	if(clksrc == 0)
	{
		//High Speed internal clock (HSI) enabled
		SystemClk = 16000000;
	}
	else if(clksrc == 1)
	{
		//High Speed external clock (HSE) enabled
		SystemClk = 8000000;
	}

	//for ahb
	temp = ((RCC->CFGR >> 4) & 0X0F);
	if(temp < 8)
	{
		ahbp = 1;
	}else
	{
		ahbp = AHB_PreScaler[temp-8];
	}

	//for apb1
	temp = ((RCC->CFGR >> 10) & 0X07 );
	if(temp < 4)
	{
		apb1p = 1;
	}else
	{
		apb1p= APB1_PreScaler[temp-4];
	}

	pclk1 = (SystemClk/ahbp)/apb1p;
	return pclk1;
}

uint32_t RCC_GetPCLK2Value(void)
{
	uint32_t SystemClk,pclk2;
	uint8_t temp,ahbp,apb2p;
	uint8_t clksrc = ((RCC->CFGR >> 2) & 0X3);
	if(clksrc == 0)
	{
		//High Speed internal clock (HSI) enabled
		SystemClk = 16000000;
	}
	else if(clksrc == 1)
	{
		//High Speed external clock (HSE) enabled
		SystemClk = 8000000;
	}

	//for ahb
	temp = ((RCC->CFGR >> 4) & 0X0F);
	if(temp < 8)
	{
		ahbp = 1;
	}else
	{
		ahbp = AHB_PreScaler[temp-8];
	}

	//for apb1
	temp = ((RCC->CFGR >> 13) & 0X07 );
	if(temp < 4)
	{
		apb2p = 1;
	}else
	{
		apb2p= APB2_PreScaler[temp-4];
	}

	pclk2 = (SystemClk/ahbp)/apb2p;
	return pclk2;
}
