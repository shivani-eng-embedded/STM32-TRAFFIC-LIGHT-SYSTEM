/*
 * stm32f446xx_i2c_driver.c
 *
 *  Created on: 08-Aug-2026
 *      Author: shivanipal
 */


/*
 * stm32f446xx_i2c_driver.c
 *
 *  Created on: 28-Jun-2026
 *      Author: shivanipal
 */


/*
 * stm32f446xx_i2c.c
 *
 *  Created on:
 *      Author:
 */

#include "stm32f446xx_i2c_driver.h"
#include <stddef.h>

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,
                                  uint8_t AppEv);

void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
    if(EnOrDi == ENABLE)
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
            I2C1_PCLK_DI();
        }
        else if(pI2Cx == I2C2)
        {
            I2C2_PCLK_DI();
        }
        else if(pI2Cx == I2C3)
        {
            I2C3_PCLK_DI();
        }
    }
}

void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
    if(EnOrDi == ENABLE)
    {
        pI2Cx->CR1 |= (1U << I2C_CR1_PE);
    }
    else
    {
        pI2Cx->CR1 &= ~(1U << I2C_CR1_PE);
    }
}


void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t EnOrDi)
{
    if(EnOrDi == I2C_ACK_ENABLE)
    {
        pI2Cx->CR1 |= (1U << I2C_CR1_ACK);
    }
    else
    {
        pI2Cx->CR1 &= ~(1U << I2C_CR1_ACK);
    }
}


uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName)
{
    if(pI2Cx->SR1 & FlagName)
    {
        return FLAG_SET;
    }

    return FLAG_RESET;
}


void I2C_Init(I2C_Handle_t *pI2CHandle)
{
    uint32_t pclk1;
    uint16_t ccr_value;
    uint8_t trise;

    I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);


    I2C_PeripheralControl(pI2CHandle->pI2Cx, DISABLE);


    pclk1 = RCC_GetPCLK1Value() / 1000000U;

    pI2CHandle->pI2Cx->CR2 &= ~(0x3FU << I2C_CR2_FREQ);
    pI2CHandle->pI2Cx->CR2 |= (pclk1 & 0x3F);


    pI2CHandle->pI2Cx->OAR1 = 0;

    pI2CHandle->pI2Cx->OAR1 |= (1U << 14);

    pI2CHandle->pI2Cx->OAR1 |=
        (pI2CHandle->I2C_Config.I2C_DeviceAddress << 1);

    if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
    {

        ccr_value = (uint16_t)
            (RCC_GetPCLK1Value() /
            (2U * pI2CHandle->I2C_Config.I2C_SCLSpeed));

        pI2CHandle->pI2Cx->CCR = (ccr_value & 0x0FFF);



        trise = pclk1 + 1U;

        pI2CHandle->pI2Cx->TRISE = trise;
    }
    else
    {


        pI2CHandle->pI2Cx->CCR |= (1U << I2C_CCR_FS);

        if(pI2CHandle->I2C_Config.I2C_FMDutyCycle ==
           I2C_FM_DUTY_2)
        {
            ccr_value = (uint16_t)
                (RCC_GetPCLK1Value() /
                (3U * pI2CHandle->I2C_Config.I2C_SCLSpeed));

            pI2CHandle->pI2Cx->CCR &= ~(1U << I2C_CCR_DUTY);
        }
        else
        {
            ccr_value = (uint16_t)
                (RCC_GetPCLK1Value() /
                (25U * pI2CHandle->I2C_Config.I2C_SCLSpeed));

            pI2CHandle->pI2Cx->CCR |= (1U << I2C_CCR_DUTY);
        }

        pI2CHandle->pI2Cx->CCR |= (ccr_value & 0x0FFF);

        trise = ((pclk1 * 300U) / 1000U) + 1U;

        pI2CHandle->pI2Cx->TRISE = trise;
    }

    I2C_ManageAcking(pI2CHandle->pI2Cx,
                     pI2CHandle->I2C_Config.I2C_ACKControl);


    I2C_PeripheralControl(pI2CHandle->pI2Cx, ENABLE);
}


static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
    pI2Cx->CR1 |= (1U << I2C_CR1_START);
}



static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
    pI2Cx->CR1 |= (1U << I2C_CR1_STOP);
}



static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx,
                                         uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1;
    SlaveAddr &= ~(1U);

    pI2Cx->DR = SlaveAddr;
}



static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx,
                                        uint8_t SlaveAddr)
{
    SlaveAddr = SlaveAddr << 1;
    SlaveAddr |= 1U;

    pI2Cx->DR = SlaveAddr;
}



static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
    volatile uint32_t dummy;

    dummy = pI2CHandle->pI2Cx->SR1;
    dummy = pI2CHandle->pI2Cx->SR2;

    (void)dummy;
}




void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,
                        uint8_t *pTxBuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr,
                        uint8_t Sr)
{
    uint32_t timeout;



    I2C_GenerateStartCondition(pI2CHandle->pI2Cx);



    timeout = 1000000;

    while(!I2C_GetFlagStatus(
                pI2CHandle->pI2Cx,
                I2C_FLAG_SB))
    {
        if(timeout-- == 0)
        {
            return;
        }
    }



    I2C_ExecuteAddressPhaseWrite(
        pI2CHandle->pI2Cx,
        SlaveAddr
    );



    timeout = 1000000;

    while(1)
    {

        if(I2C_GetFlagStatus(
                pI2CHandle->pI2Cx,
                I2C_FLAG_ADDR))
        {
            break;
        }



        if(I2C_GetFlagStatus(
                pI2CHandle->pI2Cx,
                I2C_FLAG_AF))
        {


            pI2CHandle->pI2Cx->SR1 &=
                ~(1U << I2C_SR1_AF);


            I2C_GenerateStopCondition(
                pI2CHandle->pI2Cx
            );

            return;
        }


        if(timeout-- == 0)
        {
            return;
        }
    }




    I2C_ClearADDRFlag(pI2CHandle);


    while(Len > 0)
    {
        timeout = 1000000;

        while(!I2C_GetFlagStatus(
                    pI2CHandle->pI2Cx,
                    I2C_FLAG_TXE))
        {
            if(timeout-- == 0)
            {
                return;
            }
        }



        pI2CHandle->pI2Cx->DR = *pTxBuffer;

        pTxBuffer++;
        Len--;
    }




    timeout = 1000000;

    while(!I2C_GetFlagStatus(
                pI2CHandle->pI2Cx,
                I2C_FLAG_BTF))
    {
        if(timeout-- == 0)
        {
            return;
        }
    }




    if(Sr == I2C_DISABLE_SR)
    {
        I2C_GenerateStopCondition(
            pI2CHandle->pI2Cx
        );
    }
}



uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,
                             uint8_t *pTxBuffer,
                             uint32_t Len,
                             uint8_t SlaveAddr,
                             uint8_t Sr)
{
    uint8_t state = pI2CHandle->TxRxState;

    if((state != I2C_BUSY_IN_TX) && (state != I2C_BUSY_IN_RX))
    {
        pI2CHandle->pTxBuffer = pTxBuffer;
        pI2CHandle->TxLen     = Len;
        pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
        pI2CHandle->DevAddr   = SlaveAddr;
        pI2CHandle->Sr        = Sr;

        I2C_GenerateStartCondition(pI2CHandle->pI2Cx);


        pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITBUFEN);
        pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITEVTEN);
        pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITERREN);
    }

    return state;
}



uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,
                                uint8_t *pRxBuffer,
                                uint32_t Len,
                                uint8_t SlaveAddr,
                                uint8_t Sr)
{
    uint8_t state = pI2CHandle->TxRxState;

    if((state != I2C_BUSY_IN_TX) && (state != I2C_BUSY_IN_RX))
    {
        pI2CHandle->pRxBuffer = pRxBuffer;
        pI2CHandle->RxLen     = Len;
        pI2CHandle->RxSize    = Len;
        pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
        pI2CHandle->DevAddr   = SlaveAddr;
        pI2CHandle->Sr        = Sr;


        I2C_GenerateStartCondition(pI2CHandle->pI2Cx);


        pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITBUFEN);
        pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITEVTEN);
        pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITERREN);
    }

    return state;
}

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
    uint32_t temp1;
    uint32_t temp2;
    uint32_t temp3;


    temp1 = pI2CHandle->pI2Cx->CR2 &
            (1U << I2C_CR2_ITEVTEN);

    temp2 = pI2CHandle->pI2Cx->CR2 &
            (1U << I2C_CR2_ITBUFEN);

    temp3 = pI2CHandle->pI2Cx->SR1 &
            (1U << I2C_SR1_SB);

    if(temp1 && temp3)
    {
        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            I2C_ExecuteAddressPhaseWrite(
                pI2CHandle->pI2Cx,
                pI2CHandle->DevAddr
            );
        }
        else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {
            I2C_ExecuteAddressPhaseRead(
                pI2CHandle->pI2Cx,
                pI2CHandle->DevAddr
            );
        }
    }



    temp3 = pI2CHandle->pI2Cx->SR1 &
            (1U << I2C_SR1_ADDR);

    if(temp1 && temp3)
    {
        if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {

            if(pI2CHandle->RxSize == 1)
            {
                I2C_ManageAcking(
                    pI2CHandle->pI2Cx,
                    I2C_ACK_DISABLE
                );
            }


            else if(pI2CHandle->RxSize == 2)
            {
                I2C_ManageAcking(
                    pI2CHandle->pI2Cx,
                    I2C_ACK_DISABLE
                );

                pI2CHandle->pI2Cx->CR1 |=
                    (1U << I2C_CR1_POS);
            }
        }


        I2C_ClearADDRFlag(pI2CHandle);
    }



    temp3 = pI2CHandle->pI2Cx->SR1 &
            (1U << I2C_SR1_TXE);

    if(temp1 && temp2 && temp3)
    {
        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            if(pI2CHandle->TxLen > 0)
            {
                pI2CHandle->pI2Cx->DR =
                    *(pI2CHandle->pTxBuffer);

                pI2CHandle->pTxBuffer++;

                pI2CHandle->TxLen--;
            }
        }
    }



    temp3 = pI2CHandle->pI2Cx->SR1 &
            (1U << I2C_SR1_RXNE);

    if(temp1 && temp2 && temp3)
    {
        if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {

            if(pI2CHandle->RxSize == 1)
            {
                *(pI2CHandle->pRxBuffer) =
                    pI2CHandle->pI2Cx->DR;

                pI2CHandle->pRxBuffer++;

                pI2CHandle->RxLen--;

                if(pI2CHandle->Sr == I2C_DISABLE_SR)
                {
                    I2C_GenerateStopCondition(
                        pI2CHandle->pI2Cx
                    );
                }

                I2C_ManageAcking(
                    pI2CHandle->pI2Cx,
                    I2C_ACK_ENABLE
                );

                I2C_CloseReceiveData(
                    pI2CHandle
                );

                I2C_ApplicationEventCallback(
                    pI2CHandle,
                    I2C_EV_RX_CMPLT
                );
            }


            else if(pI2CHandle->RxLen > 2)
            {
                *(pI2CHandle->pRxBuffer) =
                    pI2CHandle->pI2Cx->DR;

                pI2CHandle->pRxBuffer++;

                pI2CHandle->RxLen--;
            }
        }
    }


    temp3 = pI2CHandle->pI2Cx->SR1 &
            (1U << I2C_SR1_BTF);

    if(temp1 && temp3)
    {

        if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
        {
            if((pI2CHandle->TxLen == 0) &&
               (pI2CHandle->pI2Cx->SR1 &
                (1U << I2C_SR1_TXE)))
            {
                if(pI2CHandle->Sr == I2C_DISABLE_SR)
                {
                    I2C_GenerateStopCondition(
                        pI2CHandle->pI2Cx
                    );
                }

                I2C_CloseSendData(
                    pI2CHandle
                );

                I2C_ApplicationEventCallback(
                    pI2CHandle,
                    I2C_EV_TX_CMPLT
                );
            }
        }



        else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
        {

            if(pI2CHandle->RxLen == 2)
            {
                if(pI2CHandle->Sr == I2C_DISABLE_SR)
                {
                    I2C_GenerateStopCondition(
                        pI2CHandle->pI2Cx
                    );
                }


                *(pI2CHandle->pRxBuffer) =
                    pI2CHandle->pI2Cx->DR;

                pI2CHandle->pRxBuffer++;


                *(pI2CHandle->pRxBuffer) =
                    pI2CHandle->pI2Cx->DR;

                pI2CHandle->pRxBuffer++;

                pI2CHandle->RxLen = 0;


                pI2CHandle->pI2Cx->CR1 &=
                    ~(1U << I2C_CR1_POS);


                I2C_ManageAcking(
                    pI2CHandle->pI2Cx,
                    I2C_ACK_ENABLE
                );

                I2C_CloseReceiveData(
                    pI2CHandle
                );

                I2C_ApplicationEventCallback(
                    pI2CHandle,
                    I2C_EV_RX_CMPLT
                );
            }


            else if(pI2CHandle->RxLen == 2)
            {
                if(pI2CHandle->Sr == I2C_DISABLE_SR)
                {
                    I2C_GenerateStopCondition(
                        pI2CHandle->pI2Cx
                    );
                }


                I2C_ManageAcking(
                    pI2CHandle->pI2Cx,
                    I2C_ACK_DISABLE
                );
            }
        }
    }
}


void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

    pI2CHandle->pTxBuffer = NULL;
    pI2CHandle->TxLen = 0;
    pI2CHandle->TxRxState = I2C_READY;
}

void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);
    pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

    pI2CHandle->pRxBuffer = NULL;
    pI2CHandle->RxLen = 0;
    pI2CHandle->RxSize = 0;
    pI2CHandle->TxRxState = I2C_READY;
}

uint32_t RCC_GetPCLK1Value(void)
{
    uint32_t pclk1;
    uint32_t system_clock;
    uint8_t ahbp;
    uint8_t apb1p;

    uint16_t AHB_PreScaler[8] =
        {2, 4, 8, 16, 64, 128, 256, 512};

    uint8_t APB1_PreScaler[4] =
        {2, 4, 8, 16};

    system_clock = 16000000U;

    ahbp = (RCC->CFGR >> 4) & 0xF;

    if(ahbp < 8)
    {
        system_clock = system_clock;
    }
    else
    {
        system_clock =
            system_clock /
            AHB_PreScaler[ahbp - 8];
    }

    apb1p = (RCC->CFGR >> 10) & 0x7;

    if(apb1p < 4)
    {
        pclk1 = system_clock;
    }
    else
    {
        pclk1 =
            system_clock /
            APB1_PreScaler[apb1p - 4];
    }

    return pclk1;
}


__attribute__((weak))
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,
                                  uint8_t AppEv)
{
    (void)pI2CHandle;
    (void)AppEv;
}














