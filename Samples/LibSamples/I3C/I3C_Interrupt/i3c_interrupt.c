/***********************************************************************************************************************
    @file    i3c_interrupt.c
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
#include "i3c_interrupt.h"

/**
  * @addtogroup MM32F0160_LibSamples
  * @{
  */

/**
  * @addtogroup I3C
  * @{
  */

/**
  * @addtogroup I3C_Interrupt
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/


/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/
extern unsigned char I3c_Txdata[256];
extern unsigned char I3c_Rxdata[256];
extern unsigned char buff_addr , send_buff_addr;
extern volatile unsigned int i3cTxCnt, i3cRxCnt;
extern volatile unsigned char send_allow_flag;

/* Private functions **************************************************************************************************/

 
/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void I3CInitSlaverMode_INT(unsigned char TarAddress)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    NVIC_InitTypeDef  NVIC_InitStructure;
	
    RCC_APB1PeriphClockCmd(RCC_AHBENR_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1ENR_I3C, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = I3C1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_11 ;//I3C DAT
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10 ;//I3C CLK
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_PinAFConfig(GPIOB,GPIO_PinSource11,GPIO_AF_0);
    GPIO_PinAFConfig(GPIOB,GPIO_PinSource10,GPIO_AF_0);

    I3C_ITConfig(I3C1, I3C_IT_START, ENABLE );
    I3C_ITConfig(I3C1, I3C_IT_RXPEND, ENABLE );

    I3C_StaticAddressConfig(I3C1, TarAddress);

    I3C_Cmd(I3C1, ENABLE );
} 
  
/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void I3C_Interrupt_Sample(void)
{
	uint32_t i = 0;
	
    buff_addr = 0;
	
    for(i=0; i<256; i++)
	{
        I3c_Rxdata[i] = 0;
	}
	
    for(i=0; i<256; i++)
	{
        I3c_Txdata[i] = i;
	}
	
    i3cTxCnt = 0;
    i3cRxCnt = 0;

	I3CInitSlaverMode_INT(FLASH_DEVICE_ADDR);
    I3C_ClearFlag(I3C1, I3C_FLAG_STOP);
 
	send_allow_flag = 0;
		
    i=8000000;
    while(i--);//wait test complete,The i3c master must start within this time !
	
	
    for(i=0; i<DATA_LENTH; i++)
    {
        if(I3c_Rxdata[buff_addr+i] != I3c_Txdata[send_buff_addr+i])
            break;
    }
	
    if(i >= DATA_LENTH)
        printf("\r\nTest OK");
    else
        printf("\r\nTest FAIL or timeout");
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

