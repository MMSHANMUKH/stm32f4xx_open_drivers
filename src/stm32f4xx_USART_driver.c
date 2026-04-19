/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */

#include "stm32f4xx.h"

void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate)
{
  uint32_t PCLKx;

  uint32_t usartdiv;

  uint32_t M_part,F_part;

  uint32_t tempreg=0;


  if(pUSARTx == USART1 || pUSARTx == USART6)
  {
	   PCLKx = RCC_GetPCLK2Value();
  }else
  {
	   PCLKx = RCC_GetPCLK1Value();
  }

  if(pUSARTx->CR1 & (1 << USART_CR1_OVER8))
  {
	   //OVER8 = 1 , over sampling by 8
	   usartdiv = ((25 * PCLKx) / (2 *BaudRate));
  }else
  {
	   //over sampling by 16
	   usartdiv = ((25 * PCLKx) / (4 *BaudRate));
  }

  M_part = usartdiv/100;
  tempreg |= M_part << 4;

  F_part = (usartdiv - (M_part * 100));
  if(pUSARTx->CR1 & ( 1 << USART_CR1_OVER8))
   {
	  //OVER8 = 1 , over sampling by 8
	  F_part = ((( F_part * 8)+ 50) / 100)& ((uint8_t)0x07);

   }else
   {
	   //over sampling by 16
	   F_part = ((( F_part * 16)+ 50) / 100) & ((uint8_t)0x0F);

   }

  tempreg |= F_part;
  pUSARTx->BRR = tempreg;

}



void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
				{
					if(pUSARTx == USART1)
					{
						USART1_PCLK_EN();
					}
					else if(pUSARTx == USART2)
					{
						USART2_PCLK_EN();
					}
					else if(pUSARTx == USART6)
					{
						USART6_PCLK_EN();
					}
				}
				else
			   {
				   if(pUSARTx == USART1)
					{
						USART1_PCLK_DIS();
					}
					else if(pUSARTx == USART2)
					{
						USART2_PCLK_DIS();
					}
					else if(pUSARTx == USART6)
					{
						USART6_PCLK_DIS();
					}
				}

}

void USART_DeInit(USART_RegDef_t *pUSARTx)
{
				if(pUSARTx == USART1)
				{
					USART1_REG_RESET();
				}
				else if(pUSARTx == USART2)
				{
					USART2_REG_RESET();
				}
				else if(pUSARTx == USART6)
				{
					USART6_REG_RESET();
				}
}

void USART_Init(USART_Handle_t *pUSARTHandle)
{
		uint32_t tempreg=0;

		//Enable Peripheral Clock
		 USART_PeriClockControl(pUSARTHandle->pUSARTx, ENABLE);

		if ( pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_RX)
		{
			//code to enable the Receiver bit field
			tempreg|= (1 << USART_CR1_RE);
		}
		else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_TX)
		{
			//code to enable the Transmitter bit field
			tempreg |= (1 << USART_CR1_TE);
		}
		else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_TXRX)
		{
			//enable both Transmitter and Receiver bit fields
			tempreg |= (( 1 << USART_CR1_TE) | ( 1 << USART_CR1_RE));
		}

		tempreg |= pUSARTHandle->USART_Config.USART_WordLength << USART_CR1_M ;

		if ( pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN)
		{
			tempreg |= ( 1 << USART_CR1_PCE);

			//enable EVEN parity
			//Not required because by default EVEN parity will be selected once you enable the parity control
		}
		else if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD )
		{
		    tempreg |= ( 1 << USART_CR1_PCE);

		    //enable ODD parity
		    tempreg |= ( 1 << USART_CR1_PS);
		}

		pUSARTHandle->pUSARTx->CR1 = tempreg;


		tempreg=0;

		tempreg |= pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP0;

		pUSARTHandle->pUSARTx->CR2 = tempreg;

		tempreg=0;
		//Configuration of USART hardware flow control
		if ( pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS)
		{
			tempreg |= ( 1 << USART_CR3_CTSE);

		}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_RTS)
		{
			tempreg |= ( 1 << USART_CR3_RTSE);

		}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
		{
		    tempreg |= (1 << USART_CR3_CTSE);
		    tempreg	|= (1 << USART_CR3_RTSE);
		}


		pUSARTHandle->pUSARTx->CR3 = tempreg;


}

void USART_SendData(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len)
{
   	    uint16_t *pdata;

		for(uint32_t i = 0 ; i < Len; i++)
		{
			while(! USART_GetFlagStatus(pUSARTHandle->pUSARTx,USART_FLAG_TXE));

	         //Check the USART_WordLength item for 9BIT or 8BIT in a frame
			if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
			{
				//if 9BIT, load the DR with 2bytes masking the bits other than first 9 bits
				pdata = (uint16_t*) pTxBuffer;
				pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t)0x01FF);

				//check for USART_ParityControl
				if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
				{
					pTxBuffer++;
					pTxBuffer++;
				}
				else
				{
					//Parity bit is used in this transfer . so , 8bits of user data will be sent
					//The 9th bit will be replaced by parity bit by the hardware
					pTxBuffer++;
				}
			}
			else
			{
				pUSARTHandle->pUSARTx->DR = (*pTxBuffer  & (uint8_t)0xFF);
				pTxBuffer++;
			}
		}

		while( ! USART_GetFlagStatus(pUSARTHandle->pUSARTx,USART_FLAG_TC));
}

void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len)
{
		for(uint32_t i = 0 ; i < Len; i++)
		{
			while(!USART_GetFlagStatus(pUSARTHandle->pUSARTx,USART_FLAG_RXNE));

			//Check the USART_WordLength to decide whether we are going to receive 9bit of data in a frame or 8 bit
			if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
			{
				if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
				{
					//No parity is used. so, all 9bits will be of user data
					*((uint16_t*) pRxBuffer) = (pUSARTHandle->pUSARTx->DR  & (uint16_t)0x01FF);
					pRxBuffer++;
					pRxBuffer++;
				}
				else
				{
					*pRxBuffer = (pUSARTHandle->pUSARTx->DR  & (uint8_t)0xFF);
					 pRxBuffer++;
				}
			}
			else
			{
				if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
				{
					 *pRxBuffer = (uint8_t) (pUSARTHandle->pUSARTx->DR & (uint8_t)0xFF);
				}

				else
				{
					//Parity is used
					 *pRxBuffer = (uint8_t) (pUSARTHandle->pUSARTx->DR  & (uint8_t)0x7F);
				}
				pRxBuffer++;
			}
		}

}

uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len)
{
//	uint8_t txstate = pUSARTHandle->T;
//
//	if(txstate != USART_BUSY_IN_TX)
//	{
//		pUSARTHandle->TODO = Len;
//		pUSARTHandle->pTxBuffer = TODO;
//		pUSARTHandle->TxBusyState = TODO;
//
//		//Implement the code to enable interrupt for TXE
//		TODO
//
//
//		//Implement the code to enable interrupt for TC
//		TODO
//
//
//	}
//	return txstate;
}

uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len)
{
//	uint8_t rxstate = pUSARTHandle->TODO;
//
//	if(rxstate != TODO)
//	{
//		pUSARTHandle->RxLen = Len;
//		pUSARTHandle->pRxBuffer = TODO;
//		pUSARTHandle->RxBusyState = TODO;
//
//		//Implement the code to enable interrupt for RXNE
//		TODO
//
//	}
//	return rxstate;
}

void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{

}

void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{

}

void USART_IRQHandling(USART_Handle_t *pHandle)
{

}

void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t EnOrDi)
{

}

uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx , uint32_t FlagName)
{
	if(pUSARTx->SR & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}

void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName)
{

}

void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t AppEv)
{

}

