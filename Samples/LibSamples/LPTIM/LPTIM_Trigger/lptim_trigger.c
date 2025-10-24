/***********************************************************************************************************************
    @file    lptim_trigger.c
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
#define _LPTIM_TRIGGER_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "lptim_trigger.h"

/**
  * @addtogroup MM32F0160_LibSamples
  * @{
  */

/**
  * @addtogroup LPTIM
  * @{
  */

/**
  * @addtogroup LPTIM_Trigger
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/
#define LSE_VALUE   (32768U)

/* Private variables **************************************************************************************************/

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LPTIM_Configure(void)
{
    GPIO_InitTypeDef            GPIO_InitStruct;
    NVIC_InitTypeDef            NVIC_InitStruct;
    LPTIM_TimeBaseInit_TypeDef  LPTIM_TimeBaseStruct;
    RCC_ClocksTypeDef           RCC_Clocks;

    RCC_GetClocksFreq(&RCC_Clocks);

    RCC_APB2PeriphClockCmd(RCC_APB2ENR_LPTIM, ENABLE);

    LPTIM_TimeBaseStructInit(&LPTIM_TimeBaseStruct);
    LPTIM_TimeBaseStruct.ClockSource    = LPTIM_PCLK_Source;
    LPTIM_TimeBaseStruct.CountMode      = LPTIM_CONTINUOUS_COUNT_Mode;
    LPTIM_TimeBaseStruct.OutputMode     = LPTIM_PULSE_TRIG_Mode;
    LPTIM_TimeBaseStruct.Waveform       = LPTIM_CycleSquareOutput_Mode;
    LPTIM_TimeBaseStruct.Polarity       = LPTIM_Positive_Wave;
    LPTIM_TimeBaseStruct.ClockDivision  = LPTIM_CLK_DIV1;

    if (LPTIM_LSE_Source == LPTIM_TimeBaseStruct.ClockSource)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1ENR_PWR | RCC_APB1ENR_BKP, ENABLE);
        PWR_BackupAccessCmd(ENABLE);

        RCC_LSEConfig(RCC_LSE_ON);

        while (RESET == RCC_GetFlagStatus(RCC_FLAG_LSERDY))
        {
            __NOP();
        }

        LPTIM_SetCompare(LPTIM1, (LSE_VALUE / 1000) / 2 - 1);
        LPTIM_SetTarget(LPTIM1, (LSE_VALUE / 1000) - 1);
    }
    else if (LPTIM_LSI_Source == LPTIM_TimeBaseStruct.ClockSource)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1ENR_PWR | RCC_APB1ENR_BKP, ENABLE);
        PWR_BackupAccessCmd(ENABLE);

        RCC_LSICmd(ENABLE);

        while (RESET == RCC_GetFlagStatus(RCC_FLAG_LSIRDY))
        {
            __NOP();
        }

        LPTIM_SetCompare(LPTIM1, (LSI_VALUE / 1000) / 2 - 1);
        LPTIM_SetTarget(LPTIM1, (LSI_VALUE / 1000) - 1);
    }
    else
    {
        LPTIM_SetCompare(LPTIM1, (RCC_Clocks.PCLK2_Frequency / 2000) / 2 - 1);
        LPTIM_SetTarget(LPTIM1, (RCC_Clocks.PCLK2_Frequency / 2000) - 1);
    }

    LPTIM_TimeBaseInit(LPTIM1, &LPTIM_TimeBaseStruct);

    LPTIM_InputTrigEdgeConfig(LPTIM1, LPTIM_ExInputDownEdge);
    LPTIM_InputTrigSourceConfig(LPTIM1, LPTIM_External_PIN_Trig);

    LPTIM_ITConfig(LPTIM1, LPT_IE_TRIGIE, ENABLE);

    NVIC_InitStruct.NVIC_IRQChannel = LPTIM1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPriority = 0x01;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    RCC_AHBPeriphClockCmd(RCC_AHBENR_GPIOC, ENABLE);

    GPIO_PinAFConfig(GPIOC, GPIO_PinSource2, GPIO_AF_3);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_10 | GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    LPTIM_Cmd(LPTIM1, ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LPTIM_Trigger_Sample(void)
{
    printf("\r\nTest %s", __FUNCTION__);

    LPTIM_InterruptFlag = 0;

    LPTIM_Configure();

    printf("\r\nShort PC2(LPTIM_TRIGGER) and PC10(K3), press K3 to test...");

    while (1)
    {
        if (1 == LPTIM_InterruptFlag)
        {
            LPTIM_InterruptFlag = 0;

            PLATFORM_LED_Toggle(LED3);

            printf("\r\nLPTIM Counter : %d", LPTIM_GetCounter(LPTIM1));
        }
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

