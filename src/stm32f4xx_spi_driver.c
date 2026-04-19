/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */


#include "stm32f4xx_spi_driver.h"
#include "stm32f4xx.h"




static void spi_ovr_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxnxe_interrupt_handle(SPI_Handle_t *pSPIHandle);

/*
 * Peripheral Clock Setup
 */
void SPI_PeriClockContol(SPI_RegDef_t *pSPIx , uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_EN();
			}
			else if(pSPIx == SPI2)
			{
				SPI2_PCLK_EN();
			}
			else if(pSPIx == SPI3)
			{
				SPI3_PCLK_EN();
			}
		}
		else
	   {
		   if(pSPIx == SPI1)
			{
				SPI1_PCLK_DIS();
			}
			else if(pSPIx == SPI2)
			{
				SPI2_PCLK_DIS();
			}
			else if(pSPIx == SPI3)
			{
				SPI3_PCLK_DIS();
			}
		}

}


/*
 * Init or De-init
 */
void SPI_init(SPI_Handle_t *pSPIHandle)
{
	//first lets configure the SPI_CR1 register
	uint32_t tempreg = 0;

	//enable clock for the peripheral
	SPI_PeriClockContol(pSPIHandle->pSPIx, ENABLE);


	//1.configure Device Mode
	tempreg |= pSPIHandle->SPI_PinConfig.SPI_DeviceMode << SPI_CR1_MSTR;

	//2.configure the bus Config
	if(pSPIHandle->SPI_PinConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		//BIDIMODE mode should be disabled
		tempreg &= ~(1<<SPI_CR1_BIDIMODE);

	}
	else if(pSPIHandle->SPI_PinConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		//BIDIMODE mode should be Enabled
		tempreg |= (1<<SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPI_PinConfig.SPI_BusConfig ==SPI_BUS_CONFIG_SMPLX_RXONLY)
	{
		//BIDIMODE should be Disabled
		//RXONLY bit must be set
		tempreg &= ~(1<<SPI_CR1_BIDIMODE);
		tempreg |=  (1<<SPI_CR1_RXONLY);
	}

	//3. Configure the spi serial clock speed (baud rate)
	tempreg |= (pSPIHandle->SPI_PinConfig.SPI_SclkSpeed << SPI_CR1_BR);

	//4. Configure the spi DFF
	tempreg |= (pSPIHandle->SPI_PinConfig.SPI_DFF << SPI_CR1_DFF);

	//5. Configure the CPOL
	tempreg |= (pSPIHandle->SPI_PinConfig.SPI_CPOL << SPI_CR1_CPOL);

	//6. Configure the CPHA
	tempreg |= (pSPIHandle->SPI_PinConfig.SPI_CPHA << SPI_CR1_CPHA);


	pSPIHandle->pSPIx->CR1 = tempreg;

}

void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
				if(pSPIx == SPI1)
				{
					SPI1_REG_RESET();
				}
				else if(pSPIx == SPI2)
				{
					SPI2_REG_RESET();
				}
				else if(pSPIx == SPI3)
				{
					SPI3_REG_RESET();
				}
				else if(pSPIx == SPI4)
				{
					SPI4_REG_RESET();
				}
}


uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t Flagname)
{
	if(pSPIx->SR & Flagname)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}
/*
 * Data Send and Receive
 */
///////////////////////////THIS IS BLOCKING CALL///////////////////////////////
void SPI_SendData(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer,uint32_t len)
{
	while(len > 0)
	{
		//1. wait until TXE is set
		//while(!(pSPIx->SR & (1<<1)));

		while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);

		//2.check the DFF bit in CR1
		if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
		{
			//16 bit data transmission
			//1.load the data to DR register
			pSPIx->DR = *((uint16_t *)pTxBuffer);
			len--;
			len--;
			(uint16_t *)pTxBuffer++;
		}
		else
		{
			//8 bit data transmission
			//1.Load the data to DR register
			pSPIx->DR = *(pTxBuffer);
		    len--;
		    pTxBuffer++;
		}

	}
}
///////////////////////////THIS IS BLOCKING CALL///////////////////////////////
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer,uint32_t len)
{
		while(len > 0)
		{
			//1. wait until RXNE is set
			while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

			//2.check the DFF bit in CR1
			if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
			{
				//16 bit data transmission
				//1.load the data from DR register to RX buffer
			    *((uint16_t *)pRxBuffer) = pSPIx->DR;
				len--;
				len--;
				(uint16_t *)pRxBuffer++;
			}
			else
			{
				//8 bit data transmission
				//1.Load the data from DR register to RX buffer
				*(pRxBuffer) = pSPIx->DR;
			    len--;
			    pRxBuffer++;
			}

		}

}

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer,uint32_t len)
{
      uint8_t state = pSPIHandle->TxState;
      if (state != SPI_BUSY_IN_TX)
      {
			  pSPIHandle->pTxBuffer = pTxBuffer;
			  pSPIHandle->TxLen     = len;
			  pSPIHandle->TxState   = SPI_BUSY_IN_TX;
			  pSPIHandle->pSPIx->CR2 = (1 << SPI_CR2_TXEIE);
      }
      return state;
}

uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pRxBuffer,uint32_t len)
{
	 uint8_t state = pSPIHandle->RxState;
	      if (state != SPI_BUSY_IN_RX)
	      {
				  pSPIHandle->pRxBuffer = pRxBuffer;
				  pSPIHandle->RxLen     = len;
				  pSPIHandle->RxState   = SPI_BUSY_IN_RX;
				  pSPIHandle->pSPIx->CR2 = (1 << SPI_CR2_RXNEIE);
	      }
	      return state;
}

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx,uint8_t EnorDis)
{
	if(EnorDis == ENABLE)
	{
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	}
	else
	{
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}

void SPI_SSIConfig(SPI_RegDef_t *pSPIx,uint8_t EnorDis)
{
	if(EnorDis == ENABLE)
		{
			pSPIx->CR1 |= (1 << SPI_CR1_SSI);
		}
		else
		{
			pSPIx->CR1 &= ~(1 << SPI_CR1_SSI	);
		}

}

void SPI_SSOEConfig(SPI_RegDef_t *pSPIx,uint8_t EnorDis)
{
			if(EnorDis == ENABLE)
			{
				pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
			}
			else
			{
				pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
			}

}
/*
 * IRQ Configuration and Handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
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
void SPI_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority)
{
		uint8_t iprx = IRQNumber/4;
		uint8_t iprx_section = IRQNumber % 4;
		uint8_t shift_amount = (8*iprx_section)+( 8 - NO_PR_BITS_IMPLEMENTED);

	    //CHECK
	    *(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle)
{
	uint8_t temp1, temp2;
	//first lets check for TXE
	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);

	if( temp1 && temp2 )
	{
		//handle TXE
		spi_txe_interrupt_handle(pSPIHandle);
	}

	//second lets check for RXNEIE
	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);

	if( temp1 && temp2 )
	{
		//handle RXNEIE
		spi_rxnxe_interrupt_handle(pSPIHandle);
	}

	//lets check for overrun error
	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);

	if(temp1 && temp2)
	{
		spi_ovr_interrupt_handle(pSPIHandle);
	}

}

static void spi_ovr_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	uint8_t temp;
	//CLEAR THE OVR FLAG
	if(pSPIHandle-> TxState != SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;
	}
	(void)temp;
	//INFORM THE APPLICATION
	SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_OVR_ERR);        //this event callback should be defined by user

}

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
			//2.check the DFF bit in CR1
			if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
			{
				//16 bit data transmission
				//1.load the data to DR register
				pSPIHandle->pSPIx->DR = *((uint16_t *)pSPIHandle->pTxBuffer);
				pSPIHandle->TxLen--;
				pSPIHandle->TxLen--;
				(uint16_t *)pSPIHandle->pTxBuffer++;
			}
			else
			{
				//8 bit data transmission
				//1.Load the data to DR register
				pSPIHandle->pSPIx->DR = *(pSPIHandle->pTxBuffer);
				pSPIHandle->TxLen--;
			    pSPIHandle->pTxBuffer++;
			}
			if(!pSPIHandle->TxLen)
			{
				//TxLen is zero, so close the spi communication
				//Tx is over
				SPI_CloseTransmission(pSPIHandle);
                SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);       //this event callback should be defined by user
			}

}

static void spi_rxnxe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
				if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
				{
					//16 bit data transmission
					//1.load the data to DR register
				   *((uint16_t *)pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR;
					pSPIHandle->RxLen--;
					pSPIHandle->RxLen--;
					pSPIHandle->pRxBuffer--;
					pSPIHandle->pRxBuffer--;
				}
				else
				{
					//8 bit data transmission
					//1.Load the data to DR register
				   *(pSPIHandle->pRxBuffer) = (uint8_t)pSPIHandle->pSPIx->DR;
					pSPIHandle->RxLen--;
				    pSPIHandle->pRxBuffer--;
				}
				if(!pSPIHandle->TxLen)
				{
					//TxLen is zero, so close the spi communication
					//Tx is over
					SPI_CloseReception(pSPIHandle);
	                SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);      //this event callback should be defined by user
				}
}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1<< SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
    pSPIHandle->TxState = SPI_READY;

}
void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1<< SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
    pSPIHandle->RxLen = 0;
    pSPIHandle->RxState = SPI_READY;

}
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIX)
{
	uint8_t temp;
	temp = pSPIX->DR;
	temp = pSPIX->SR;
	(void)temp;

}

