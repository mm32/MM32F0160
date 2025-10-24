/***********************************************************************************************************************
    @file    mm32f0160_it.c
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
#define _MM32F0160_IT_C_

/* Files include */
#include "platform.h"
#include "i3c_Interrupt.h"
#include "mm32f0160_it.h"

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
unsigned char I3c_Txdata[256];
unsigned char I3c_Rxdata[256];
unsigned char buff_addr = 0, send_buff_addr = 0;
volatile unsigned int i3cTxCnt = 0, i3cRxCnt = 0;
volatile unsigned char send_allow_flag;

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief  This function handles NMI exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void NMI_Handler(void)
{
}

/***********************************************************************************************************************
  * @brief  This function handles Hard Fault exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void HardFault_Handler(void)
{
    /* Go to infinite loop when Hard Fault exception occurs */
    while (1)
    {
    }
}

/***********************************************************************************************************************
  * @brief  This function handles SVCall exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void SVC_Handler(void)
{
}

/***********************************************************************************************************************
  * @brief  This function handles PendSVC exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void PendSV_Handler(void)
{
}

/***********************************************************************************************************************
  * @brief  This function handles SysTick Handler
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void SysTick_Handler(void)
{
    if (0 != PLATFORM_DelayTick)
    {
        PLATFORM_DelayTick--;
    }
}

/***********************************************************************************************************************
  * @brief  This function handles I3C Handler
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void I3C1_IRQHandler (void)
{
    if(I3C_GetFlagStatus(I3C1, I3C_FLAG_START) != RESET)  
    {
        I3C_ClearFlag(I3C1, I3C_FLAG_STOP);
        I3C_ITConfig(I3C1, I3C_IT_STOP, ENABLE );

        i3cRxCnt = 0;

        I3C_ClearFlag(I3C1, I3C_FLAG_START);    
    }
	
    if(I3C_GetFlagStatus(I3C1, I3C_FLAG_RXPEND) != RESET)
    {
        if(send_allow_flag == 0)
        {
            if(i3cTxCnt == 0)
            {
                send_buff_addr = I3C_ReadByte(I3C1);
                i3cTxCnt ++;
                send_allow_flag = 1;
                I3C_ITConfig( I3C1, I3C_IT_TXSEND, ENABLE );
            }
        }
        else
        {
            if(i3cRxCnt == 0)
            {
                buff_addr = I3C_ReadByte(I3C1);
                i3cRxCnt ++;
            }
            else 
		    {
                I3c_Rxdata[(buff_addr - 1 + i3cRxCnt++)%256] = I3C_ReadByte(I3C1);
            }
        }
    }
    else if(send_allow_flag)
    {
        if(I3C_GetFlagStatus(I3C1, I3C_FLAG_TXNOTFULL) != RESET) 
        {
            I3C1->WDATAB = I3c_Txdata[(send_buff_addr - 1 + i3cTxCnt++)%256];
            if(i3cTxCnt >= (DATA_LENTH+1))
            {
                send_allow_flag = 0xFF;
                I3C_ITConfig( I3C1, I3C_IT_TXSEND, DISABLE );
                I3C_ITClearConfig(I3C1, I3C_IT_TXSEND);
            }
        }
    }
	
    if(I3C_GetFlagStatus(I3C1, I3C_FLAG_STOP) != RESET) 
	{ 
        i3cTxCnt = 0;
        i3cRxCnt = 0;
        I3C_ClearFlag(I3C1, I3C_FLAG_STOP);   
    }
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

