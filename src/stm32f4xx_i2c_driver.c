/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */


#include "stm32f4xx.h"

static void I2C_GenerateStartCondition(I2C_RegDef_t *);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *,uint8_t );
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *,uint8_t);
static void I2C_ClearADDRFlag(I2C_Handle_t *);



void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
	//Implement the code to disable ITBUFEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	//Implement the code to disable ITEVFEN Control Bit
	pI2CHandle->pI2Cx->CCR &= ~(1 << I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pRxBuffer = NULL;
	pI2CHandle->RxLen = 0;
	pI2CHandle->RxSize = 0;

	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		I2C_ManageAcking(pI2CHandle->pI2Cx,ENABLE);
	}
}


void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
	//Implement the code to disable ITBUFEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	//Implement the code to disable ITEVFEN Control Bit
	pI2CHandle->pI2Cx->CCR &= ~(1 << I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->TxLen = 0;

}


void I2C_PeriClockContol(I2C_RegDef_t *pI2Cx , uint8_t EnorDi)
{
			if(EnorDi == ENABLE)
			{
				if(pI2Cx == I2C1)
				{
					I2C1_PCLK_EN();
				}
				else if(pI2Cx == I2C2)
				{
					I2C2_PCLK_EN();
				}
				else if(pI2Cx == I2C3)
				{
					I2C3_PCLK_EN();
				}
			}
			else
		   {
			   if(pI2Cx == I2C1)
				{
					I2C1_PCLK_DIS();
				}
				else if(pI2Cx == I2C2)
				{
					I2C2_PCLK_DIS();
				}
				else if(pI2Cx == I2C3)
				{
					I2C3_PCLK_DIS();
				}
			}
}


/*
 * Init or De-init
 */
void I2C_init(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp = 0 ;

	//enable the clock for the i2cx peripheral
	I2C_PeriClockContol(pI2CHandle->pI2Cx, ENABLE);

	//ack control bit
	temp |= pI2CHandle->I2C_Config.I2C_ACKControl  << I2C_CR1_ACK;
	pI2CHandle->pI2Cx->CR1 = temp;

	//configure the freq field of CR2
	temp = 0;
	temp |= RCC_GetPCLK1Value()/1000000;
	pI2CHandle->pI2Cx->CR2 = (temp & 0x3F);

	//program the device own address
	temp |= pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;
	temp |= (1<<14) ;
	pI2CHandle->pI2Cx->OAR1	= temp;

	//CCR Calculations
	uint16_t ccr_value = 0;
	temp = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		//mode is standard mode
		ccr_value = (RCC_GetPCLK1Value()/ (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		temp |= (ccr_value & 0xFFF);
	}
	else{
		//mode is fast mode
		temp |= (1<<15);
		temp |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			ccr_value = (RCC_GetPCLK1Value()/ (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		else
		{
			ccr_value = (RCC_GetPCLK1Value()/ (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		temp |= (ccr_value & 0xFFF);
	}
	pI2CHandle->pI2Cx->CCR	= temp;

	//Trise calculation
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		//mode is standard mode
		temp = (RCC_GetPCLK1Value()/1000000U) + 1 ;

	}
	else
	{
		//mode is fast mode
		temp = ((RCC_GetPCLK1Value()*300)/100000000U)+1;
	}

	pI2CHandle->pI2Cx->TRISE = (temp & 0x3F);
}


void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
				if(pI2Cx == I2C1)
				{
					I2C1_REG_RESET();
				}
				else if(pI2Cx == I2C2)
				{
					I2C2_REG_RESET();
				}
				else if(pI2Cx == I2C3)
				{
					I2C3_REG_RESET();
				}
}


/*
 * Data Send and Receive
 */
static void I2C_ClearADDRFlag(I2C_Handle_t* pHandle)
{
	uint8_t dummy_read;
	//check for device mode
	if(pHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
	{
		//Device is in master mode
		if(pHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			if(pHandle->RxSize == 1)
			{
				//first disable the ack
				I2C_ManageAcking(pHandle->pI2Cx,DISABLE);

				//clear the ADDR flag (read SR1 , read SR2)
				dummy_read = pHandle->pI2Cx->SR1;
				dummy_read = pHandle->pI2Cx->SR2;
				(void)dummy_read;
			}
		}
		else
		{
			//clear the ADDR flag (read SR1 , read SR2)
			dummy_read = pHandle->pI2Cx->SR1;
			dummy_read = pHandle->pI2Cx->SR2;
			(void)dummy_read;
		}
	}else
	{
		//Device is in Slave mode
		//clear the ADDR flag (read SR1 , read SR2)
		dummy_read = pHandle->pI2Cx->SR1;
		dummy_read = pHandle->pI2Cx->SR2;
		(void)dummy_read;
	}

}
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx,uint8_t SlaveAddress)
{
	SlaveAddress = SlaveAddress << 1;
	SlaveAddress |= 1;             //SlaveAddress + r/nw bit
	pI2Cx->DR = SlaveAddress;
}
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx,uint8_t SlaveAddress)
{
	SlaveAddress = SlaveAddress << 1;
    SlaveAddress &= ~(1);             //SlaveAddress + r/nw bit
    pI2Cx->DR = SlaveAddress;
}

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}

void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

void I2CMasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer,uint8_t Len,uint8_t SlaveAddr)
{
	//1.Generate the START condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2.confirm that start generation is completed by checking the SB flag in the SR1
	// Note : Until SB is cleared SCL will be stretched (pulled to LOW)
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));

	//3.Send the address of the slave with r/nw bit set to w(0) (total 8 bits)
    I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,SlaveAddr);

	//4.Confirm that address phase is completed by checking the ADDR flag in the SR1
    while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

     //5.clear the ADDR flag according to its software sequence
	//Note: Until ADDR is cleared SCL will be stretched (pulled to LOW)
    I2C_ClearADDRFlag(pI2CHandle);

	//6.send the data until Len becomes
    while( Len > 0)
    {
    	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));
    	pI2CHandle->pI2Cx->DR = *pTxBuffer;
    	++pTxBuffer;
        Len--;
    }
	//7.when Len becomes zero wait for TXE=1 and BTF=1 before generating the STOP condition
	//NOTE: TXE=1 ,BTF=1, means that both SR and DR are empty and next transmission should begin
	//when BTF=1 SCL will be stretched (pulled to LOW)
    while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));

    while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));
	//8.Generate STOP condition and master need not to wait for the completion of stop condition
	//NOTE:generating STOP,automatically clears the BTF
    I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
}

void I2C_ManageAcking(I2C_RegDef_t *pI2Cx ,uint8_t EnorDis)
{
	if(EnorDis == I2C_ACK_ENABLE)
	{
		//enable the ACK
		pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	}
	else if(EnorDis == I2C_ACK_DISABLE)
	{
		//disable the ACK
		pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	}

}

void I2CMasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer,uint8_t Len,uint8_t SlaveAddr)
{
	//Generate Start Condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2.confirm that start generation is completed by checking the SB flag in the SR1
	// Note : Until SB is cleared SCL will be stretched (pulled to LOW)
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_SB));

	//3.Send the address of the slave with r/nw bit set to w(0) (total 8 bits)
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx,SlaveAddr);

	//4.Confirm that address phase is completed by checking the ADDR flag in the SR1
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

	if(Len == 1)
	{
		//disable the ACKING
		I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);

		//clear ADDR Flag
		I2C_ClearADDRFlag(pI2CHandle);

		//wait until RXNE flag is set
		while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

		//generate STOP condition
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		//read data into buffer
		*pRxBuffer = pI2CHandle->pI2Cx->DR;

		return ;
	}

	if(Len > 1)
	{
		//clear the ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		//read data until Len becomes zero
		for(uint32_t i = Len; i > 0 ;i-- )
		{
			//wait until RXNE becomes 1
			while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

			if(i == 2)
			{
				//clear ACK bit
				I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_DISABLE);

				//generate STOP Condition
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

			}
		}
		//read data from data register into buffer
		*pRxBuffer = pI2CHandle->pI2Cx->DR;

		//increment the buffer address
		pRxBuffer++;
	}

	//re-enable Acking
	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_ENABLE);
	}
}


//Data send and receive with interrupt

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t Flagname)
{
		if(pI2Cx->SR1 & Flagname)
		{
			return FLAG_SET;
		}
		return FLAG_RESET;
}

/*
 * IRQ Configuration and Handling
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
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
void I2C_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority)
{
	uint8_t iprx = IRQNumber/4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8*iprx_section)+( 8 - NO_PR_BITS_IMPLEMENTED);

    //CHECK
	*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx,uint8_t EnorDis)
{
     if(EnorDis == ENABLE)
     {
    	pI2Cx->CR1 |= (1 << I2C_CR1_PE);
     }
     else if(EnorDis == DISABLE)
     {
    	pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
     }
}

uint8_t I2CMasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer,uint8_t Len,uint8_t SlaveAddr,uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxBuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 = (1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 = (1 << I2C_CR2_ITERREN);

	}
	return busystate;
}


uint8_t I2CMasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer,uint8_t Len,uint8_t SlaveAddr,uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pRxBuffer = pRxBuffer;
		pI2CHandle->RxLen =  Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = Len; //Rxsize is used in the ISR code to manage the data reception
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 = (1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 = (1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 = (1 << I2C_CR2_ITERREN);
	}

	return busystate;
}

void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->TxLen > 0)
	{
		//1.Load data into DR register
		pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);
		//2.decrement TxLen
		pI2CHandle->TxLen --;
		//3.Increment the Buffer Address
		pI2CHandle->pTxBuffer++;
	}
}


void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{
				//We have to do data reception
	    		 if(pI2CHandle->RxSize == 1)
	    		 {
	    			 *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
	    			 pI2CHandle->RxLen--;
	    		 }

	    		 if(pI2CHandle->RxSize > 1)
	    		 {
	    			 if(pI2CHandle->RxLen == 2)
	    			 {
	    				 I2C_ManageAcking(pI2CHandle->pI2Cx, DISABLE);
	    			 }

	    			 //read DR
	    			 *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
	    			 pI2CHandle->pRxBuffer++;
	    			 pI2CHandle->RxLen--;
	    		 }
	    		 if(pI2CHandle->RxLen == 0)
	    		 {
	    			 //close I2C data reception and notify the application

	    			 //1.generate the STOP condition
	    			 if(pI2CHandle->Sr == I2C_DISABLE_SR)
	    			 {
	    				 I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
	    			 }

	    			 //2.close the I2C rx
	    			 I2C_CloseReceiveData(pI2CHandle);

	    			 //3.Notify the application
	    			 I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);

	    		 }
}

//function for handling Event Interrupt
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	uint8_t temp1,temp2,temp3;
	//Interrupt handling for both master and slave mode of a device
    temp1 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITEVTEN);
    temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITBUFEN);

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB);
	//1. Handle For interrupt generated by SB event
	//	Note : SB flag is only applicable in Master mode

    if(temp1 && temp3)
    {
    	//then the SB flag is set
    	//This block will not be executed in the Slave mode because for slave SB is always zero
    	if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
    	{
    		I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx,pI2CHandle->DevAddr);
    	}
    	else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
    	{
    		I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
    	}
    }

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR);
	//2. Handle For interrupt generated by ADDR event
	//Note : When master mode : Address is sent
	//		 When Slave mode   : Address matched with own address
    if(temp1 && temp3)
    {
      	//then the ADDR flag is set
    	I2C_ClearADDRFlag(pI2CHandle);
    }


    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF);
	//3. Handle For interrupt generated by BTF(Byte Transfer Finished) event
    if(temp1 && temp3)
    {
      	//then the BTF flag is set
    	if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
    	{
    		//make sure that TXE is set
    		if(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE))
    		{
    			//BTF and TXE both are set
               if(pI2CHandle->TxLen == 0)
               {
            	    //1. Generate the STOP condition if REPEATED start is disabled
					if(pI2CHandle->Sr == I2C_DISABLE_SR)
					{
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
					}
					//2. reset all the number elements of the handle structure
					I2C_CloseSendData(pI2CHandle);

					//3. notify the application about the transmission complete
					I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_TX_CMPLT);
               }
    		}
    	}
    	else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
    	{
    		;
    	}

    }


    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_STOPF);
	//4. Handle For interrupt generated by STOPF event
	// Note : Stop detection flag is applicable only slave mode . For master this flag will never be set
    if(temp1 && temp3)
    {
      	//then the STOPF flag is set
    	pI2CHandle->pI2Cx->CR1 |= 0x00000;

    	//Notify the application that STOP is detected
    	I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_STOP);
    }

    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE);
	//5. Handle For interrupt generated by TXE event
    if(temp1 && temp2 && temp3)
    {
    	//Check for device mode
    	//MSL is the bit in SR2 to check the mode of device ,master or slave
    	if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
    	{
			//then the ADDR flag is set
			//we have to do the data transmission
			if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
			{
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
    	}
    }


    temp3 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE);
	//6. Handle For interrupt generated by RXNE event
    if(temp1 && temp2 && temp3)
    {

    	//CHECK FOR DEVICE MODE
    	if(pI2CHandle->pI2Cx->SR2 & (1<<I2C_SR2_MSL))
    	{
    		//The device is master

    		//then the RXNE flag is set
    		if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
    	   {
    			I2C_MasterHandleRXNEInterrupt(pI2CHandle);
    	   }

    	}else
    	{
    		//The device is slave
    		if(!((pI2CHandle->pI2Cx->SR2) & (1 << I2C_SR2_TRA)))
    		{
    			I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_RCV);
    		}
    	}

    }

}

//function for handling Error Interrupt
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{

	uint32_t temp1,temp2;

    //Know the status of  ITERREN control bit in the CR2
	temp2 = (pI2CHandle->pI2Cx->CR2) & ( 1 << I2C_CR2_ITERREN);


/***********************Check for Bus error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1<< I2C_SR1_BERR);
	if(temp1  && temp2 )
	{
		//This is Bus error

		//Implement the code to clear the buss error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_BERR);

		//Implement the code to notify the application about the error
	   I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);
	}

/***********************Check for arbitration lost error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_ARLO );
	if(temp1  && temp2)
	{
		//This is arbitration lost error

		//Implement the code to clear the arbitration lost error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);
		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);

	}

/***********************Check for ACK failure  error************************************/

	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_AF);
	if(temp1  && temp2)
	{
		//This is ACK failure error

	    //Implement the code to clear the ACK failure error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);
		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
	}

/***********************Check for Overrun/underrun error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_OVR);
	if(temp1  && temp2)
	{
		//This is Overrun/underrun

	    //Implement the code to clear the Overrun/underrun error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);
		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
	}

/***********************Check for Time out error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_TIMEOUT);
	if(temp1  && temp2)
	{
		//This is Time out error

	    //Implement the code to clear the Time out error flag
		pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_TIMEOUT);
		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
	}

}


/*
 * Slave API's
 */
void I2C_SlaveSendData(I2C_RegDef_t *pI2C, uint8_t data)
{
	pI2C->DR = data;
}
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2C)
{
	 return (pI2C->DR);
}

void I2C_EnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx,uint8_t EnorDis)
{
	if(EnorDis == ENABLE)
	{
		pI2Cx->CR2 |= (1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITERREN);
		pI2Cx->CR2 |= (1 << I2C_CR2_ITEVTEN);
	}else
	{
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITERREN);
		pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);
	}
}
