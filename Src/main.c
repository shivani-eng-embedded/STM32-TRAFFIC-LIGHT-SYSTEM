#include "stm32f446xx.h"
#include "stm32f446xx_gpio_driver.h"
#include "stm32f446xx_i2c_driver.h"
#include "oled.h"
#define PED_BUTTON GPIO_PIN_NO_13
#define BUZZER_PIN GPIO_PIN_NO_7
#define EMERGENCY_BUTTON GPIO_PIN_NO_9

I2C_Handle_t I2C1Handle;

OLED_Handle_t OLED;

uint8_t Pedestrian_ButtonPressed(void);
uint8_t Emergency_ButtonPressed(void);

void Pedestrian_Crossing(void);
void Emergency_Stop(void);

void Buzzer_Init(void);
void Buzzer_ON(void);
void Buzzer_OFF(void);

uint8_t Countdown(uint8_t seconds);








#define RED_LED       GPIO_PIN_NO_5
#define YELLOW_LED    GPIO_PIN_NO_6
#define GREEN_LED     GPIO_PIN_NO_7


void delay(void)
{
    for(volatile uint32_t i = 0; i < 3000000; i++);
}



void I2C1_GPIOInit(void)
{
    GPIO_Handle_t I2C_SCL;
    GPIO_Handle_t I2C_SDA;

    GPIO_PeriClockControl(GPIOB, ENABLE);

    I2C_SCL.pGPIOx = GPIOB;

    I2C_SCL.GPIO_PinConfig.GPIO_PinNumber =
        GPIO_PIN_NO_8;

    I2C_SCL.GPIO_PinConfig.GPIO_PinMode =
        GPIO_MODE_ALTFN;

    I2C_SCL.GPIO_PinConfig.GPIO_PinSpeed =
        GPIO_SPEED_FAST;

    I2C_SCL.GPIO_PinConfig.GPIO_PinOPType =
        GPIO_OP_TYPE_OD;

    I2C_SCL.GPIO_PinConfig.GPIO_PinPuPdControl =
        GPIO_NO_PUPD;

    I2C_SCL.GPIO_PinConfig.GPIO_PinAltFunMode =
        4;


    I2C_SDA.pGPIOx = GPIOB;

    I2C_SDA.GPIO_PinConfig.GPIO_PinNumber =
        GPIO_PIN_NO_9;

    I2C_SDA.GPIO_PinConfig.GPIO_PinMode =
        GPIO_MODE_ALTFN;

    I2C_SDA.GPIO_PinConfig.GPIO_PinSpeed =
        GPIO_SPEED_FAST;

    I2C_SDA.GPIO_PinConfig.GPIO_PinOPType =
        GPIO_OP_TYPE_OD;

    I2C_SDA.GPIO_PinConfig.GPIO_PinPuPdControl =
        GPIO_NO_PUPD;

    I2C_SDA.GPIO_PinConfig.GPIO_PinAltFunMode =
        4;


    GPIO_Init(&I2C_SCL);
    GPIO_Init(&I2C_SDA);
}



void I2C1_Init(void)
{
    I2C1Handle.pI2Cx = I2C1;

    I2C1Handle.I2C_Config.I2C_SCLSpeed =
        I2C_SCL_SPEED_SM;

    I2C1Handle.I2C_Config.I2C_DeviceAddress =
        0x61;

    I2C1Handle.I2C_Config.I2C_ACKControl =
        I2C_ACK_ENABLE;

    I2C1Handle.I2C_Config.I2C_FMDutyCycle =
        I2C_FM_DUTY_2;

    I2C_Init(&I2C1Handle);
}



void TrafficLight_Init(void)
{
    GPIO_Handle_t RedLED;
    GPIO_Handle_t YellowLED;
    GPIO_Handle_t GreenLED;


    GPIO_PeriClockControl(GPIOA, ENABLE);


    RedLED.pGPIOx = GPIOA;

    RedLED.GPIO_PinConfig.GPIO_PinNumber =
        RED_LED;

    RedLED.GPIO_PinConfig.GPIO_PinMode =
        GPIO_MODE_OUT;

    RedLED.GPIO_PinConfig.GPIO_PinSpeed =
        GPIO_SPEED_FAST;

    RedLED.GPIO_PinConfig.GPIO_PinOPType =
        GPIO_OP_TYPE_PP;

    RedLED.GPIO_PinConfig.GPIO_PinPuPdControl =
        GPIO_NO_PUPD;


    YellowLED.pGPIOx = GPIOA;

    YellowLED.GPIO_PinConfig.GPIO_PinNumber =
        YELLOW_LED;

    YellowLED.GPIO_PinConfig.GPIO_PinMode =
        GPIO_MODE_OUT;

    YellowLED.GPIO_PinConfig.GPIO_PinSpeed =
        GPIO_SPEED_FAST;

    YellowLED.GPIO_PinConfig.GPIO_PinOPType =
        GPIO_OP_TYPE_PP;

    YellowLED.GPIO_PinConfig.GPIO_PinPuPdControl =
        GPIO_NO_PUPD;



    GreenLED.pGPIOx = GPIOA;

    GreenLED.GPIO_PinConfig.GPIO_PinNumber =
        GREEN_LED;

    GreenLED.GPIO_PinConfig.GPIO_PinMode =
        GPIO_MODE_OUT;

    GreenLED.GPIO_PinConfig.GPIO_PinSpeed =
        GPIO_SPEED_FAST;

    GreenLED.GPIO_PinConfig.GPIO_PinOPType =
        GPIO_OP_TYPE_PP;

    GreenLED.GPIO_PinConfig.GPIO_PinPuPdControl =
        GPIO_NO_PUPD;


    GPIO_Init(&RedLED);
    GPIO_Init(&YellowLED);
    GPIO_Init(&GreenLED);



    GPIO_WriteToOutputPin(GPIOA, RED_LED, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(GPIOA, YELLOW_LED, GPIO_PIN_RESET);
    GPIO_WriteToOutputPin(GPIOA, GREEN_LED, GPIO_PIN_RESET);
}

uint8_t pedestrian_request = 0;

uint8_t emergency_request = 0;

void Pedestrian_Init(void)
{
    GPIO_Handle_t PedButton;

    GPIO_PeriClockControl(GPIOC, ENABLE);

    PedButton.pGPIOx = GPIOC;

    PedButton.GPIO_PinConfig.GPIO_PinNumber = PED_BUTTON;
    PedButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
    PedButton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    PedButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&PedButton);
}

void Pedestrian_Crossing(void)
{
    char time[3];

    OLED_Clear(&OLED);

    OLED_SetCursor(&OLED, 0, 0);
    OLED_WriteString(&OLED, "PEDESTRIAN");

    OLED_SetCursor(&OLED, 1, 0);
    OLED_WriteString(&OLED, "WALK");

    for(int i = 10; i >= 1; i--)
    {

        if(Emergency_ButtonPressed())
        {
            Buzzer_OFF();

            emergency_request = 1;

            Emergency_Stop();

            return;
        }

        time[0] = '0' + (i / 10);
        time[1] = '0' + (i % 10);
        time[2] = '\0';

        OLED_SetCursor(&OLED, 6, 0);
        OLED_WriteString(&OLED, "TIME:");

        OLED_SetCursor(&OLED, 6, 35);
        OLED_WriteString(&OLED, time);


        if(i <= 5)
        {
            Buzzer_ON();

            for(volatile uint32_t j = 0;
                j < 250000;
                j++);

            Buzzer_OFF();

            for(volatile uint32_t j = 0;
                j < 80000;
                j++);
        }
        else
        {
            Buzzer_OFF();

            delay();
        }
    }


    Buzzer_OFF();

    OLED_Clear(&OLED);

    OLED_SetCursor(&OLED, 0, 0);
    OLED_WriteString(&OLED, "PEDESTRIAN WALK");

    OLED_SetCursor(&OLED, 1, 0);
    OLED_WriteString(&OLED, "DONT WALK");

    delay();

    Buzzer_OFF();
}


uint8_t Pedestrian_ButtonPressed(void)
{
    if(GPIO_ReadFromInputPin(GPIOC, PED_BUTTON) == GPIO_PIN_RESET)
    {
        return 1;
    }

    return 0;
}


void Buzzer_Init(void)
{
    GPIO_Handle_t Buzzer;

    GPIO_PeriClockControl(GPIOC, ENABLE);

    Buzzer.pGPIOx = GPIOC;

    Buzzer.GPIO_PinConfig.GPIO_PinNumber = BUZZER_PIN;
    Buzzer.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    Buzzer.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    Buzzer.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    Buzzer.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&Buzzer);

    GPIO_WriteToOutputPin(
        GPIOC,
        BUZZER_PIN,
        GPIO_PIN_RESET
    );
}

void Buzzer_ON(void)
{
    GPIO_WriteToOutputPin(
        GPIOC,
        BUZZER_PIN,
        GPIO_PIN_SET
    );
}

void Buzzer_OFF(void)
{
    GPIO_WriteToOutputPin(
        GPIOC,
        BUZZER_PIN,
        GPIO_PIN_RESET
    );
}


void Emergency_Init(void)
{
    GPIO_Handle_t EmergencyButton;

    GPIO_PeriClockControl(GPIOA, ENABLE);

    EmergencyButton.pGPIOx = GPIOA;

    EmergencyButton.GPIO_PinConfig.GPIO_PinNumber = EMERGENCY_BUTTON;
    EmergencyButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
    EmergencyButton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    EmergencyButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

    GPIO_Init(&EmergencyButton);
}

uint8_t Emergency_ButtonPressed(void)
{
    if(GPIO_ReadFromInputPin(GPIOA, EMERGENCY_BUTTON) == GPIO_PIN_RESET)
    {
        return 1;
    }

    return 0;
}

uint8_t Countdown(uint8_t seconds)
{
    char time[3];

    for(int i = seconds; i >= 1; i--)
    {
        time[0] = '0' + (i / 10);
        time[1] = '0' + (i % 10);
        time[2] = '\0';

        OLED_SetCursor(&OLED, 6, 0);
        OLED_WriteString(&OLED, "TIME:");

        OLED_SetCursor(&OLED, 6, 35);
        OLED_WriteString(&OLED, time);


        if(Pedestrian_ButtonPressed())
        {
            pedestrian_request = 1;
        }

        if(Emergency_ButtonPressed())
        {
            emergency_request = 1;
            return 1;
        }

        for(int j = 0; j < 10; j++)
        {
            for(volatile uint32_t k = 0; k < 300000; k++);

            if(Pedestrian_ButtonPressed())
            {
                pedestrian_request = 1;
            }

            if(Emergency_ButtonPressed())
            {
                emergency_request = 1;
                return 1;
            }
        }
    }

    return 0;
}

void Emergency_Stop(void)
{

    GPIO_WriteToOutputPin(
        GPIOA,
        RED_LED,
        GPIO_PIN_SET
    );

    GPIO_WriteToOutputPin(
        GPIOA,
        YELLOW_LED,
        GPIO_PIN_RESET
    );

    GPIO_WriteToOutputPin(
        GPIOA,
        GREEN_LED,
        GPIO_PIN_RESET
    );


    Buzzer_OFF();

    OLED_Clear(&OLED);

    OLED_SetCursor(&OLED, 0, 0);
    OLED_WriteString(&OLED, "EMERGENCY");

    OLED_SetCursor(&OLED, 1, 0);
    OLED_WriteString(&OLED, "STOP");


    while(Emergency_ButtonPressed())
    {

        GPIO_WriteToOutputPin(
            GPIOA,
            RED_LED,
            GPIO_PIN_SET
        );
    }

    emergency_request = 0;
}



int main(void)
{


    TrafficLight_Init();
    Buzzer_Init();


    I2C1_GPIOInit();

    I2C1_Init();


    Pedestrian_Init();
    Emergency_Init();
    OLED.pI2CHandle = &I2C1Handle;

    OLED.I2C_Address = 0x3C;

    OLED_Init(&OLED);

    while(1)
      {


          GPIO_WriteToOutputPin(
              GPIOA,
              RED_LED,
              GPIO_PIN_SET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              YELLOW_LED,
              GPIO_PIN_RESET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              GREEN_LED,
              GPIO_PIN_RESET
          );


          OLED_ClearPages(&OLED, 0, 5);


          OLED_SetCursor(&OLED, 0, 0);
          OLED_WriteString(&OLED, "RED");

          OLED_SetCursor(&OLED, 1, 0);
          OLED_WriteString(&OLED, "STOP");

          OLED_SetCursor(&OLED, 2, 0);
          OLED_WriteHindiRuko(&OLED, 2);

          OLED_SetCursor(&OLED, 5, 0);
          OLED_WriteJapaneseStop(&OLED, 5);



          if(Countdown(10))
          {
              Emergency_Stop();
          }


          GPIO_WriteToOutputPin(
              GPIOA,
              RED_LED,
              GPIO_PIN_RESET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              YELLOW_LED,
              GPIO_PIN_SET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              GREEN_LED,
              GPIO_PIN_RESET
          );


          OLED_Clear(&OLED);


          OLED_SetCursor(&OLED, 0, 0);
          OLED_WriteString(&OLED, "YELLOW");

          OLED_SetCursor(&OLED, 1, 0);
          OLED_WriteString(&OLED, "WAIT");

          OLED_SetCursor(&OLED, 2, 0);
          OLED_WriteString(&OLED, "RUKO");

          OLED_SetCursor(&OLED, 4, 0);
          OLED_WriteJapaneseWait(&OLED, 4);




          if(Countdown(3))
          {
              Emergency_Stop();
          }

          GPIO_WriteToOutputPin(
              GPIOA,
              RED_LED,
              GPIO_PIN_RESET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              YELLOW_LED,
              GPIO_PIN_RESET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              GREEN_LED,
              GPIO_PIN_SET
          );


          OLED_ClearPages(&OLED, 0, 5);


          OLED_SetCursor(&OLED, 0, 0);
          OLED_WriteString(&OLED, "GREEN");

          OLED_SetCursor(&OLED, 1, 0);
          OLED_WriteString(&OLED, "GO");

          OLED_SetCursor(&OLED, 2, 0);
          OLED_WriteHindiJao(&OLED, 2);

          OLED_SetCursor(&OLED, 5, 0);
          OLED_WriteJapaneseGo(&OLED, 5);



          if(Countdown(10))
          {
              Emergency_Stop();
          }

          GPIO_WriteToOutputPin(
              GPIOA,
              RED_LED,
              GPIO_PIN_RESET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              YELLOW_LED,
              GPIO_PIN_SET
          );

          GPIO_WriteToOutputPin(
              GPIOA,
              GREEN_LED,
              GPIO_PIN_RESET
          );


          OLED_Clear(&OLED);


          OLED_SetCursor(&OLED, 0, 0);
          OLED_WriteString(&OLED, "YELLOW");

          OLED_SetCursor(&OLED, 1, 0);
          OLED_WriteString(&OLED, "WAIT");

          OLED_SetCursor(&OLED, 2, 0);
          OLED_WriteString(&OLED, "RUKO");

          OLED_SetCursor(&OLED, 5, 0);
          OLED_WriteJapaneseWait(&OLED, 5);




          if(Countdown(3))
          {
              Emergency_Stop();
          }


          if(pedestrian_request)
          {

              GPIO_WriteToOutputPin(
                  GPIOA,
                  RED_LED,
                  GPIO_PIN_SET
              );

              GPIO_WriteToOutputPin(
                  GPIOA,
                  YELLOW_LED,
                  GPIO_PIN_RESET
              );

              GPIO_WriteToOutputPin(
                  GPIOA,
                  GREEN_LED,
                  GPIO_PIN_RESET
              );


              Pedestrian_Crossing();


              pedestrian_request = 0;
          }
      }
  }

