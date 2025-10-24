/***********************************************************************************************************************
    @file    i3c_dma.c
    @author  FAE Team
    @date    15-Aug-2023
    @brief   THIS FILE PROVIDES ALL THE SYSTEM FUNCTIONS.
  **********************************************************************************************************************
    @attention

    <h2><center>&copy; Copyright(c) <2023> <MindMotion></center></h2>

      Redistribution and use in source and binary forms, with or without modification, are permitted provided that the
    following conditions are met:
    1. Redistributions of source code must retain the above copyright notice,
       this list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and
       the following disclaimer in the documentation and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or
       promote products derived from this software without specific prior written permission.

      THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
    INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
    DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
    SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
    SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
    WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
    OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *********************************************************************************************************************/

/* Define to prevent recursive inclusion */
#define _I3C_DMA_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "i3c_dma.h"

/**
  * @addtogroup MM32F0160_LibSamples
  * @{
  */

/**
  * @addtogroup I3C
  * @{
  */

/**
  * @addtogroup I3C_DMA
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/
#define DATA_LENTH   16
#define FLASH_DEVICE_ADDR  0x80

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/
unsigned char I3c_Txdata[256];
unsigned char I3c_Rxdata[256];
unsigned char buff_addr = 0, send_buff_addr = 0;

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void I3CInitSlaverMode(I3C_TypeDef *I3Cx, uint8_t TarAddress)
{
    GPIO_InitTypeDef  GPIO_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_AHBENR_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1ENR_I3C, ENABLE);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_11 ; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10 ; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_0);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_0);

    I3C_StaticAddressConfig(I3C1, TarAddress);

    I3C_Cmd(I3C1, ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/  
void I3C_DMA_TX_S(unsigned char *tx_buf,unsigned short size)
{

    DMA_InitTypeDef DMA_InitStruct;
    RCC_AHBPeriphClockCmd(RCC_AHBENR_DMA, ENABLE);
    DMA_DeInit(DMA1_Channel4);

    DMA_InitStruct.DMA_PeripheralBaseAddr =(u32) &(I3C1->WDATAB);
    DMA_InitStruct.DMA_MemoryBaseAddr = (unsigned int)tx_buf;
    DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralDST;
    DMA_InitStruct.DMA_BufferSize = size;
    DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable ;
    DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Word;
    DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStruct.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStruct.DMA_Priority = DMA_Priority_Low;
    DMA_InitStruct.DMA_M2M = DMA_M2M_Disable;
    DMA_InitStruct.DMA_Auto_reload = DMA_Auto_Reload_Disable;
    DMA_Init(DMA1_Channel4, &DMA_InitStruct);
    DMA_Cmd(DMA1_Channel4, ENABLE);

    I3C1->DMACTRL |= (0x2 << I3C_DMACTRL_DMATB_Pos);

    while(DMA_GetFlagStatus(DMA1_FLAG_TC4) == 0) 
    {
	}
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void I3C_DMA_RX_S(unsigned char *rx_buf,unsigned short size)
{

    DMA_InitTypeDef DMA_InitStruct;
    RCC_AHBPeriphClockCmd(RCC_AHBENR_DMA, ENABLE);

    DMA_DeInit(DMA1_Channel5);

    DMA_InitStruct.DMA_PeripheralBaseAddr =(u32) &(I3C1->RDATAB);
    DMA_InitStruct.DMA_MemoryBaseAddr = (u32)rx_buf;
    DMA_InitStruct.DMA_DIR = DMA_DIR_PeripheralSRC;
    DMA_InitStruct.DMA_BufferSize = size;
    DMA_InitStruct.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStruct.DMA_MemoryInc = DMA_MemoryInc_Enable ;
    DMA_InitStruct.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    DMA_InitStruct.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStruct.DMA_Mode = DMA_Mode_Normal;
    DMA_InitStruct.DMA_Priority = DMA_Priority_Low;
    DMA_InitStruct.DMA_M2M = DMA_M2M_Disable;
    DMA_InitStruct.DMA_Auto_reload = DMA_Auto_Reload_Disable;
    DMA_Init(DMA1_Channel5, &DMA_InitStruct);
    DMA_Cmd(DMA1_Channel5, ENABLE);

    I3C1->DMACTRL |= (0x2 << I3C_DMACTRL_DMAFB_Pos);

    while(DMA_GetFlagStatus(DMA1_FLAG_TC5) == 0) 
    {
	}
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void I3C_DMA_Sample(void)
{
    int i;

    I3CInitSlaverMode(I3C1,FLASH_DEVICE_ADDR);

    for(i=0; i<32; i++)
	{
        I3c_Txdata[i] = i+0x50;
	}

    I3C_DMA_RX_S((uint8_t *)I3c_Rxdata, 1); 
    I3C_DMA_TX_S((uint8_t *)I3c_Txdata, 16);

    I3C_DMA_RX_S((uint8_t *)I3c_Rxdata, 16+1); 

    buff_addr = I3c_Rxdata[0];
	
    for(i=0; i<16; i++)
    {
        if(I3c_Txdata[i] != I3c_Rxdata[i+1])
        {
            break;
        }
    }
	
    if(i >= 16)
        printf("\r\nTest OK");
    else
        printf("\r\nTest FAIL");	
    
}


/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/********************************************** (C) Copyright MindMotion **********************************************/

