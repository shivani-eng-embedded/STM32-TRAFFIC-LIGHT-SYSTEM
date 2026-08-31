/*
 * oled.h
 *
 *  Created on: 08-Aug-2026
 *      Author: shivanipal
 */

#ifndef OLED_H_
#define OLED_H_
#include "stm32f446xx_i2c_driver.h"
#define OLED_I2C_ADDR 0x3C

typedef struct
{
    I2C_Handle_t *pI2CHandle;
    uint8_t I2C_Address;

} OLED_Handle_t;



void OLED_Init(OLED_Handle_t *pOLEDHandle);

void OLED_WriteCommand(OLED_Handle_t *pOLEDHandle,
                       uint8_t command);

void OLED_WriteData(OLED_Handle_t *pOLEDHandle,
                    uint8_t data);

void OLED_ClearPage(OLED_Handle_t *pOLEDHandle);
void OLED_ClearPages(OLED_Handle_t *pOLEDHandle,
                     uint8_t startPage,
                     uint8_t endPage);

void OLED_Clear(OLED_Handle_t *pOLEDHandle);

void OLED_SetCursor(OLED_Handle_t *pOLEDHandle,
                    uint8_t row,
                    uint8_t column);

void OLED_WriteChar(OLED_Handle_t *pOLEDHandle,
                    char character);

void OLED_WriteString(OLED_Handle_t *pOLEDHandle,
                      char *string);




void OLED_WritePage(OLED_Handle_t *pOLEDHandle);


void OLED_WriteHindiRuko(OLED_Handle_t *pOLEDHandle, uint8_t row);
void OLED_WriteHindiJao(OLED_Handle_t *pOLEDHandle, uint8_t row);

void OLED_WriteHindiBitmap(OLED_Handle_t *pOLEDHandle,
        const uint8_t *bitmap);




void OLED_WriteJapaneseStop(OLED_Handle_t *pOLEDHandle,
                            uint8_t row)
;

void OLED_WriteJapaneseWait(OLED_Handle_t *pOLEDHandle,
                            uint8_t row);

void OLED_WriteJapaneseGo(OLED_Handle_t *pOLEDHandle,
                          uint8_t row);







#endif /* OLED_H_ */
