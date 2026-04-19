/*
 *      Author: M M Shanmukh
 *      Firmware Development
 */

#ifndef INC_STM32F4XX_SPI_DRIVER_H_
#define INC_STM32F4XX_SPI_DRIVER_H_

#include "stm32f4xx.h"


//"i am feeling very happy to write this driver file i dont know why...!!!!"


//Bit positions for CR1 register
#define SPI_CR1_CPHA           0
#define SPI_CR1_CPOL           1
#define SPI_CR1_MSTR           2
#define SPI_CR1_BR             3
#define SPI_CR1_SPE            6
#define SPI_CR1_LSB_FRST       7
#define SPI_CR1_SSI            8
#define SPI_CR1_SSM            9
#define SPI_CR1_RXONLY         10
#define SPI_CR1_DFF            11
#define SPI_CR1_CRC_NXT        12
#define SPI_CR1_CRC_EN         13
#define SPI_CR1_BIDI_OE        14
#define SPI_CR1_BIDIMODE       15


//Bit Positions for CR2 register
#define SPI_CR2_RXDMAEN       0
#define SPI_CR2_TXDMAEN       1
#define SPI_CR2_SSOE          2
#define SPI_CR2_RESERVED      3
#define SPI_CR2_FRF           4
#define SPI_CR2_ERRIE         5
#define SPI_CR2_RXNEIE        6
#define SPI_CR2_TXEIE         7


//Bit Positions for SR register
#define SPI_SR_RXNE           0
#define SPI_SR_TXE            1
#define SPI_SR_CHSIDE         2
#define SPI_SR_UDR            3
#define SPI_SR_CRCERR         4
#define SPI_SR_MODF           5
#define SPI_SR_OVR            6
#define SPI_SR_BSY            7
#define SPI_SR_FRE            8


#define  SPI_READY            0
#define  SPI_BUSY_IN_RX       1
#define  SPI_BUSY_IN_TX       2
#define  SPI_EVENT_TX_CMPLT   1
#define  SPI_EVENT_RX_CMPLT   2
#define  SPI_EVENT_OVR_ERR    3
#define  SPI_EVENT_CRC_ERR    4

typedef struct{
	uint8_t SPI_DeviceMode;
    uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
    uint8_t SPI_CPHA;
    uint8_t SPI_CPOL;
    uint8_t SPI_SSM;
}SPI_PinConfig_t;

typedef struct{
     SPI_RegDef_t *pSPIx ;
     SPI_PinConfig_t SPI_PinConfig ;
     uint8_t *pTxBuffer;
     uint8_t *pRxBuffer;
     uint32_t TxLen;
     uint32_t RxLen;
     uint8_t  TxState;
     uint8_t  RxState;
}SPI_Handle_t;


/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_MASTER      1
#define SPI_DEVICE_MODE_SLAVE       0


/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD             1
#define SPI_BUS_CONFIG_HD             2
#define SPI_BUS_CONFIG_SMPLX_RXONLY   3




/*
 * @SPI_SclkSpeed
 */
#define SPI_SCLK_SPEED_DIV2            0
#define SPI_SCLK_SPEED_DIV4            1
#define SPI_SCLK_SPEED_DIV8            2
#define SPI_SCLK_SPEED_DIV16           3
#define SPI_SCLK_SPEED_DIV32           4
#define SPI_SCLK_SPEED_DIV64           5
#define SPI_SCLK_SPEED_DIV128          6
#define SPI_SCLK_SPEED_DIV256          7


/*
 * @SPI_DFF
 */
#define SPI_DFF_8BITS                  0
#define SPI_DFF_16BITS                 1



/*
 * @SPI_CPOL
 */
#define SPI_CPOL_HIGH                  1
#define SPI_CPOL_LOW                   0


/*
 * @SPI_CPHA
 */
#define SPI_CPHA_HIGH                  1
#define SPI_CPHA_LOW                   0



/*
 * @SPI_SSM
 */
#define SPI_SSM_EN                     1
#define SPI_SSM_DIS                    0



/*
 * SPI related status flags definitions
 */
#define SPI_TXE_FLAG                  (1 << SPI_SR_TXE)
#define SPI_RXNE_FLAG                 (1 << SPI_SR_RXNE)
#define SPI_BUSY_FLAG                 (1 << SPI_SR_BSY)








/*
 * API definitions of SPI peripheral
 */

/*
 * Peripheral Clock Setup
 */
void SPI_PeriClockContol(SPI_RegDef_t *pSPIx , uint8_t EnorDi);


/*
 * Init or De-init
 */
void SPI_init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);


/*
 * Data Send and Receive
 */
void SPI_SendData(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer,uint32_t len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer,uint32_t len);


/*
 * Data send and receive with interrupt
 */
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer,uint32_t len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle,uint8_t *pRxBuffer,uint32_t len);
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t Flagname);

/*
 * IRQ Configuration and Handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void SPI_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);
void SPI_SSIConfig(SPI_RegDef_t *pSPIx,uint8_t EnorDis);
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx,uint8_t EnorDis);
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx,uint8_t EnorDis);
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIX);
void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv);

#endif /* INC_STM32F4XX_SPI_DRIVER_H_ */
