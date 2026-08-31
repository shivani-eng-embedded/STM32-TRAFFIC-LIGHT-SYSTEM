/*
 * stm32f446xx_gpio_driver.c
 *
 *  Created on: 08-Aug-2026
 *      Author: shivanipal
 */


/*
 * stm32f446xx_gpio.c
 *
 *  Created on: 18-Jun-2026
 *      Author: shivanipal
*/
#include "stm32f446xx.h"
#include "stm32f446xx_gpio_driver.h"



#define GPIO_MODE_IN        0
#define GPIO_MODE_OUT       1
#define GPIO_MODE_ALTFN    2
#define GPIO_MODE_ANALOG   3
#define GPIO_MODE_IT_FT     4
#define GPIO_MODE_IT_RT    5
#define GPIO_MODE_IT_RFT   6


#define GPIO_OP_TYPE_PP    0
#define GPIO_OP_TYPE_OD   1


#define GPIO_SPEED_LOW        0
#define GPIO_SPEED_MEDIUM     1
#define GPIO_SPEED_FAST       2
#define GPIO_SPEED_HIGH       3


#define GPIO_NO_PUPD          0
#define GPIO_PIN_PU           1
#define GPIO_PIN_PD           2




\



void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t EnorDi){




	if(EnorDi == ENABLE)
	{
		if(pGPIOx == GPIOA){

		GPIOA_PCLK_EN();


		}



		else if(pGPIOx == GPIOB){

		GPIOB_PCLK_EN();
	}



		else if(pGPIOx == GPIOC){

				GPIOC_PCLK_EN();
			}




		else if(pGPIOx == GPIOD){

						GPIOD_PCLK_EN();
					}




						else if(pGPIOx == GPIOE){

								GPIOE_PCLK_EN();
							}



								else	if(pGPIOx == GPIOF){

										GPIOF_PCLK_EN();
									}






										else	if(pGPIOx == GPIOG){

												GPIOG_PCLK_EN();
											}




												else if(pGPIOx == GPIOH){

														GPIOH_PCLK_EN();
													}
												else if(pGPIOx == GPIOI){

													GPIOI_PCLK_EN();
												}
	}


	else{

		if(EnorDi == DISABLE)
		{
			if(pGPIOx == GPIOA){

			GPIOA_PCLK_DI();


			}



			else if(pGPIOx == GPIOB){

			GPIOB_PCLK_DI();
		}



			else if(pGPIOx == GPIOC){

					GPIOC_PCLK_DI();
				}




			else if(pGPIOx == GPIOD){

							GPIOD_PCLK_DI();
						}




							else if(pGPIOx == GPIOE){

									GPIOE_PCLK_DI();
								}



									else	if(pGPIOx == GPIOF){

											GPIOF_PCLK_DI();
										}






											else	if(pGPIOx == GPIOG){

													GPIOG_PCLK_DI();
												}




													else if(pGPIOx == GPIOH){

															GPIOH_PCLK_DI();
														}
													else if(pGPIOx == GPIOI){

														GPIOI_PCLK_DI();
													}







	}




}

}



	void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
	{
	    uint32_t temp = 0;

	    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode
	            << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

	    pGPIOHandle->pGPIOx->MODER &= ~(0x3 <<
	            (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

	    pGPIOHandle->pGPIOx->MODER |= temp;

	    temp = 0;
	    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed
	            << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

	    pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 <<
	            (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

	    pGPIOHandle->pGPIOx->OSPEEDR |= temp;

	    temp = 0;
	    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl
	            << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

	    pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 <<
	            (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

	    pGPIOHandle->pGPIOx->PUPDR |= temp;

	    temp = 0;
	    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType
	            << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

	    pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 <<
	            pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

	    pGPIOHandle->pGPIOx->OTYPER |= temp;



	    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
	    {
	        uint8_t temp1, temp2;

	        temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
	        temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;

	        pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xF << (4 * temp2));

	        pGPIOHandle->pGPIOx->AFR[temp1] |=
	            (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * temp2));
	    }
	    else{

	    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
	    {


	        EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

	        EXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	    }
	    else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
	    {

	        EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);


	        EXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	    }
	    else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT)
	    {


	        EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	        EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	    }

	    uint8_t temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4;
	    uint8_t temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4;

	    uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);

	    SYSCFG_PCLK_EN();



	    SYSCFG->EXTICR[temp1] &= ~(0xF << (temp2 * 4));
	    SYSCFG->EXTICR[temp1] |=  (portcode << (temp2 * 4));


	    EXTI->IMR |=
	        (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

	    }



}

	void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
	{
	    if(pGPIOx == GPIOA)
	        GPIOA_REG_RESET();
	    else if(pGPIOx == GPIOB)
	        GPIOB_REG_RESET();
	    else if(pGPIOx == GPIOC)
	        GPIOC_REG_RESET();
	    else if(pGPIOx == GPIOD)
	        GPIOD_REG_RESET();
	    else if(pGPIOx == GPIOE)
	        GPIOE_REG_RESET();
	}









uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber){

	uint8_t value;
	value = (uint8_t)((pGPIOx-> IDR >> PinNumber) & 0x00000001);

	return value;

}
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx){

	uint16_t value;
		value = (uint16_t)(pGPIOx-> IDR ) ;

		return value;


}



void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint8_t Value){


if(Value == GPIO_PIN_SET)
{

	pGPIOx ->ODR |= (1<< PinNumber);

}
else{

	pGPIOx ->ODR &= ~(1<< PinNumber);


}
}
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,uint16_t Value){
	pGPIOx ->ODR = Value;


}
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber){


	pGPIOx ->ODR ^= (1<< PinNumber);





}
void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority,uint8_t EnorDi){


	    if(EnorDi == ENABLE)
	    {
	        if(IRQNumber <= 31)
	        {
	            *NVIC_ISER0 |= (1 << IRQNumber);
	        }
	        else if(IRQNumber > 31 && IRQNumber < 64)
	        {
	            *NVIC_ISER1 |= (1 << (IRQNumber % 32));
	        }
	        else if(IRQNumber >= 64 && IRQNumber < 96)
	        {
	            *NVIC_ISER2 |= (1 << (IRQNumber % 64));
	        }
	    }
	    else
	    {
	        if(IRQNumber <= 31)
	        {
	            *NVIC_ICER0 |= (1 << IRQNumber);
	        }
	        else if(IRQNumber > 31 && IRQNumber < 64)
	        {
	            *NVIC_ICER1 |= (1 << (IRQNumber % 32));
	        }
	        else if(IRQNumber >= 64 && IRQNumber < 96)
	        {
	            *NVIC_ICER2 |= (1 << (IRQNumber % 64));
	        }
	    }
}


void GPIO_IRQHandling(uint8_t PinNumber)
{
    if(EXTI->PR & (1 << PinNumber))
    {
        EXTI->PR |= (1 << PinNumber);
    }
}
















