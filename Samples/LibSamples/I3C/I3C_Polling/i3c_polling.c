/***********************************************************************************************************************
    @file    i3c_polling.c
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
#define _I3C_POLLING_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "i3c_polling.h"

/**
  * @addtogroup MM32F0160_LibSamples
  * @{
  */

/**
  * @addtogroup I3C
  * @{
  */

/**
  * @addtogroup I3C_Polling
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
void I3C_Polling_Sample(void)
{
    uint32_t i = 0;
    static uint8_t i3cTxCnt = 0, i3cRxCnt = 0;

    I3CInitSlaverMode(I3C1, FLASH_DEVICE_ADDR);

 
    for(i = 0; i < 256; i++)
	{
        I3c_Txdata[i] = i;
	}
    i3cTxCnt = 0;

    while(I3C_GetFlagStatus(I3C1, I3C_FLAG_START) == RESET) 
    {
	}
	
    I3C_ClearFlag(I3C1, I3C_FLAG_STOP);
		
    while(1)
    {
        if(I3C_GetFlagStatus(I3C1, I3C_FLAG_RXPEND) != RESET)
        {
            send_buff_addr = I3C_ReadByte(I3C1);
            i3cTxCnt ++;
        }
		
        if((I3C_GetFlagStatus(I3C1, I3C_FLAG_TXNOTFULL) != RESET) && (i3cTxCnt != 0)) 
		{
            I3C1->WDATAB = I3c_Txdata[send_buff_addr - 1 + i3cTxCnt++];
        }
		
        if(I3C_GetFlagStatus(I3C1, I3C_FLAG_STOP) != RESET)
		{
            break;
        }
    }

    buff_addr = 0;

    while(i3cRxCnt < (DATA_LENTH+1))
    {
        if(I3C_GetFlagStatus(I3C1, I3C_FLAG_RXPEND) != RESET)
        {
            if(i3cRxCnt == 0) 
			{
                buff_addr = I3C_ReadByte(I3C1);
                i3cRxCnt ++;
            }
            else 
			{
                I3c_Rxdata[ (buff_addr - 1 + i3cRxCnt++)%256 ] = I3C_ReadByte(I3C1);
            }
        }
    }

    for(i=0; i<DATA_LENTH; i++)
    {
        if(I3c_Rxdata[buff_addr+i] != I3c_Txdata[send_buff_addr+i])
            break;
    }
	
    if(i >= DATA_LENTH)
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

