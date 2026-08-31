#include "oled.h"




static const uint8_t hindi_jao_page0[32] =
{
    0x00, 0x00, 0xA0, 0x20,
    0x20, 0x20, 0xA0, 0xA0,
    0xA0, 0xE0, 0x20, 0x20,
    0x20, 0xE0, 0x20, 0x20,
    0x00, 0x20, 0x20, 0x20,
    0xC0, 0x00, 0x20, 0xE2,
    0x22, 0x2C, 0xF0, 0x20,
    0x20, 0x00, 0x00, 0x00
};


static const uint8_t hindi_jao_page1[32] =
{
    0x00, 0x00, 0x00, 0x03,
    0x04, 0x08, 0x09, 0x06,
    0x00, 0x1F, 0x00, 0x00,
    0x00, 0x1F, 0x00, 0x01,
    0x06, 0x04, 0x09, 0x09,
    0x0E, 0x02, 0x02, 0x1F,
    0x00, 0x00, 0x1F, 0x00,
    0x00, 0x00, 0x00, 0x00
};


void OLED_Init(OLED_Handle_t *pOLEDHandle)
{
    OLED_WriteCommand(pOLEDHandle, 0xAE);

    OLED_WriteCommand(pOLEDHandle, 0xD5);
    OLED_WriteCommand(pOLEDHandle, 0x80);

    OLED_WriteCommand(pOLEDHandle, 0xA8);
    OLED_WriteCommand(pOLEDHandle, 0x3F);

    OLED_WriteCommand(pOLEDHandle, 0xD3);
    OLED_WriteCommand(pOLEDHandle, 0x00);

    OLED_WriteCommand(pOLEDHandle, 0x40);

    OLED_WriteCommand(pOLEDHandle, 0x8D);
    OLED_WriteCommand(pOLEDHandle, 0x14);

    OLED_WriteCommand(pOLEDHandle, 0x20);
    OLED_WriteCommand(pOLEDHandle, 0x02);

    OLED_WriteCommand(pOLEDHandle, 0xA1);

    OLED_WriteCommand(pOLEDHandle, 0xC8);

    OLED_WriteCommand(pOLEDHandle, 0xDA);
    OLED_WriteCommand(pOLEDHandle, 0x12);

    OLED_WriteCommand(pOLEDHandle, 0x81);
    OLED_WriteCommand(pOLEDHandle, 0x7F);

    OLED_WriteCommand(pOLEDHandle, 0xA6);

    OLED_WriteCommand(pOLEDHandle, 0xD9);
    OLED_WriteCommand(pOLEDHandle, 0xF1);

    OLED_WriteCommand(pOLEDHandle, 0xDB);
    OLED_WriteCommand(pOLEDHandle, 0x40);

    OLED_WriteCommand(pOLEDHandle, 0xA4);

    OLED_WriteCommand(pOLEDHandle, 0xAF);
}


void OLED_WriteCommand(OLED_Handle_t *pOLEDHandle,
                       uint8_t command)
{
    uint8_t data[2];



    data[0] = 0x00;
    data[1] = command;

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        data,
        2,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}

void OLED_WriteData(OLED_Handle_t *pOLEDHandle,
                    uint8_t data)
{
    uint8_t buffer[2];

    buffer[0] = 0x40;
    buffer[1] = data;

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        2,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}
void OLED_ClearPage(OLED_Handle_t *pOLEDHandle)
{
    uint8_t buffer[17];

    buffer[0] = 0x40;

    for(int block = 0; block < 8; block++)
    {

        for(int i = 0; i < 16; i++)
        {
            buffer[i + 1] = 0x00;
        }

        I2C_MasterSendData(
            pOLEDHandle->pI2CHandle,
            buffer,
            17,
            pOLEDHandle->I2C_Address,
            I2C_DISABLE_SR
        );
    }
}

void OLED_ClearPages(OLED_Handle_t *pOLEDHandle,
                     uint8_t startPage,
                     uint8_t endPage)
{
    for(int page = startPage; page <= endPage; page++)
    {
        OLED_WriteCommand(
            pOLEDHandle,
            0xB0 + page
        );

        OLED_WriteCommand(
            pOLEDHandle,
            0x00
        );

        OLED_WriteCommand(
            pOLEDHandle,
            0x10
        );

        OLED_ClearPage(pOLEDHandle);
    }
}


void OLED_Clear(OLED_Handle_t *pOLEDHandle)
{
    for(int page = 0; page < 8; page++)
    {
        OLED_WriteCommand(
            pOLEDHandle,
            0xB0 + page
        );

        OLED_WriteCommand(
            pOLEDHandle,
            0x00
        );

        OLED_WriteCommand(
            pOLEDHandle,
            0x10
        );

        OLED_ClearPage(pOLEDHandle);
    }
}
void OLED_SetCursor(OLED_Handle_t *pOLEDHandle,
                    uint8_t row,
                    uint8_t column)
{


    OLED_WriteCommand(
        pOLEDHandle,
        0xB0 + row
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x00 + (column & 0x0F)
    );
    OLED_WriteCommand(
        pOLEDHandle,
        0x10 + ((column >> 4) & 0x0F)
    );
}


static const uint8_t font5x7[][5] =
{

    {0x00, 0x00, 0x00, 0x00, 0x00},


    {0x7E, 0x11, 0x11, 0x7E, 0x00},


    {0x7F, 0x49, 0x49, 0x36, 0x00},

    {0x3E, 0x41, 0x41, 0x22, 0x00},

    {0x7F, 0x41, 0x41, 0x3E, 0x00},

    {0x7F, 0x49, 0x49, 0x41, 0x00},

    {0x7F, 0x09, 0x09, 0x01, 0x00},

    {0x3E, 0x41, 0x51, 0x32, 0x00},

    {0x7F, 0x08, 0x08, 0x7F, 0x00},

    {0x00, 0x41, 0x7F, 0x41, 0x00},

    {0x20, 0x40, 0x41, 0x3F, 0x00},

    {0x7F, 0x08, 0x14, 0x63, 0x00},

    {0x7F, 0x40, 0x40, 0x40, 0x00},

    {0x7F, 0x06, 0x06, 0x7F, 0x00},

    {0x7F, 0x06, 0x18, 0x7F, 0x00},

    {0x3E, 0x41, 0x41, 0x3E, 0x00},

    {0x7F, 0x09, 0x09, 0x06, 0x00},


    {0x3E, 0x41, 0x61, 0x7E, 0x00},

    {0x7F, 0x09, 0x19, 0x66, 0x00},


    {0x46, 0x49, 0x49, 0x31, 0x00},

    {0x01, 0x7F, 0x01, 0x01, 0x00},

    {0x3F, 0x40, 0x40, 0x3F, 0x00},


    {0x1F, 0x20, 0x40, 0x3F, 0x00},


    {0x7F, 0x30, 0x30, 0x7F, 0x00},

    {0x63, 0x14, 0x14, 0x63, 0x00},

    {0x07, 0x08, 0x70, 0x07, 0x00},

    {0x61, 0x51, 0x49, 0x47, 0x00},

    {0x3E, 0x51, 0x49, 0x45, 0x3E},

    {0x00, 0x42, 0x7F, 0x40, 0x00},


    {0x42, 0x61, 0x51, 0x49, 0x46},

    {0x21, 0x41, 0x45, 0x4B, 0x31},


    {0x18, 0x14, 0x12, 0x7F, 0x10},

    {0x27, 0x45, 0x45, 0x45, 0x39},


    {0x3C, 0x4A, 0x49, 0x49, 0x30},

    {0x01, 0x71, 0x09, 0x05, 0x03},


    {0x36, 0x49, 0x49, 0x49, 0x36},

    {0x06, 0x49, 0x49, 0x29, 0x1E}
};

void OLED_WriteChar(OLED_Handle_t *pOLEDHandle,
                    char character)
{
    uint8_t index;
    uint8_t buffer[7];


    if(character == ' ')
    {
        index = 0;
    }

    else if(character >= 'A' && character <= 'Z')
    {
        index = (character - 'A') + 1;
    }

    else if(character >= '0' && character <= '9')
    {
        index = (character - '0') + 27;
    }

    else
    {
        return;
    }

    buffer[0] = 0x40;

    for(int i = 0; i < 5; i++)
    {
        buffer[i + 1] = font5x7[index][i];
    }

    buffer[6] = 0x00;

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        7,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}





void OLED_WriteString(OLED_Handle_t *pOLEDHandle,
                      char *string)
{
    while(*string != '\0')
    {
        OLED_WriteChar(
            pOLEDHandle,
            *string
        );

        string++;
    }
}

void OLED_WritePage(OLED_Handle_t *pOLEDHandle)
{
    uint8_t buffer[129];

    buffer[0] = 0x40;

    for(int i = 0; i < 128; i++)
    {
        buffer[i + 1] = 0xFF;
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        129,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}

static const uint8_t hindi_ruko_page0[32] =
{
    0x30, 0xB0, 0xB0, 0x30,
    0xF0, 0xF0, 0xB0, 0xB0,
    0xB0, 0x30, 0x30, 0xB0,
    0xB0, 0xB0, 0xB0, 0xB0,
    0xF0, 0xF0, 0x30, 0x30,
    0x30, 0x33, 0x31, 0x33,
    0xF7, 0xFE, 0x30, 0x30,
    0x00, 0x00, 0x00, 0x00
};

static const uint8_t hindi_ruko_page1[32] =
{
    0x01, 0x07, 0x0F, 0x1F,
    0x3B, 0x31, 0x10, 0x0F,
    0x0F, 0x00, 0x00, 0x0F,
    0x0F, 0x09, 0x08, 0x0D,
    0x3F, 0x3F, 0x03, 0x01,
    0x1F, 0x3F, 0x06, 0x00,
    0x3F, 0x3F, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};



void OLED_WriteHindiRuko(OLED_Handle_t *pOLEDHandle, uint8_t row)
{
    uint8_t buffer[33];


    OLED_WriteCommand(
        pOLEDHandle,
        0xB0 + row
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x00
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x10
    );

    buffer[0] = 0x40;

    for(int i = 0; i < 32; i++)
    {
        buffer[i + 1] = hindi_ruko_page0[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        33,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );



    OLED_WriteCommand(
        pOLEDHandle,
        0xB0 + row + 1
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x00
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x10
    );

    buffer[0] = 0x40;

    for(int i = 0; i < 32; i++)
    {
        buffer[i + 1] = hindi_ruko_page1[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        33,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );

}

void OLED_WriteHindiJao(OLED_Handle_t *pOLEDHandle, uint8_t row)
{
    uint8_t buffer[33];

    OLED_WriteCommand(pOLEDHandle, 0xB0 + row);
    OLED_WriteCommand(pOLEDHandle, 0x00);
    OLED_WriteCommand(pOLEDHandle, 0x10);

    buffer[0] = 0x40;

    for(int i = 0; i < 32; i++)
    {
        buffer[i + 1] = hindi_jao_page0[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        33,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );

    OLED_WriteCommand(pOLEDHandle, 0xB0 + row + 1);
    OLED_WriteCommand(pOLEDHandle, 0x00);
    OLED_WriteCommand(pOLEDHandle, 0x10);

    buffer[0] = 0x40;

    for(int i = 0; i < 32; i++)
    {
        buffer[i + 1] = hindi_jao_page1[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        33,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}

void OLED_WriteHindiBitmap(OLED_Handle_t *pOLEDHandle,
                           const uint8_t *bitmap)
{
    uint8_t buffer[9];

    buffer[0] = 0x40;

    for(int i = 0; i < 8; i++)
    {
        buffer[i + 1] = bitmap[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        9,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}


static const uint8_t japanese_tomare[32] =
{

    0x08, 0x08, 0x7F, 0x08,
    0x08, 0x7F, 0x08, 0x08,

    0x10, 0x10, 0x7C, 0x10,
    0x3E, 0x22, 0x3E, 0x00,

    0x08, 0x04, 0x7E, 0x08,
    0x18, 0x28, 0x48, 0x08,


    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

void OLED_WriteJapaneseStop(OLED_Handle_t *pOLEDHandle,
                            uint8_t row)
{
    uint8_t buffer[33];

    OLED_WriteCommand(pOLEDHandle, 0xB0 + row);
    OLED_WriteCommand(pOLEDHandle, 0x00);
    OLED_WriteCommand(pOLEDHandle, 0x10);

    buffer[0] = 0x40;

    for(int i = 0; i < 32; i++)
    {
        buffer[i + 1] = japanese_tomare[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        33,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}
static const uint8_t japanese_matte[32] =
{
    0x08, 0x08, 0x7F, 0x14,
    0x22, 0x14, 0x08, 0x08,

    0x00, 0x18, 0x24, 0x18,
    0x00, 0x00, 0x00, 0x00,

    0x00, 0x7E, 0x08, 0x10,
    0x20, 0x10, 0x08, 0x00,

    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

void OLED_WriteJapaneseWait(OLED_Handle_t *pOLEDHandle,
                            uint8_t row)
{
    uint8_t buffer[33];

    OLED_WriteCommand(
        pOLEDHandle,
        0xB0 + row
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x00
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x10
    );

    buffer[0] = 0x40;

    for(int i = 0; i < 32; i++)
    {
        buffer[i + 1] = japanese_matte[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        33,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}
static const uint8_t japanese_susume[32] =
{

    0x08, 0x7F, 0x14, 0x22,
    0x14, 0x7F, 0x08, 0x08,

    0x08, 0x04, 0x3E, 0x12,
    0x22, 0x42, 0x3C, 0x00,

    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,

    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

void OLED_WriteJapaneseGo(OLED_Handle_t *pOLEDHandle,
                          uint8_t row)
{
    uint8_t buffer[33];

    OLED_WriteCommand(
        pOLEDHandle,
        0xB0 + row
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x00
    );

    OLED_WriteCommand(
        pOLEDHandle,
        0x10
    );

    buffer[0] = 0x40;

    for(int i = 0; i < 32; i++)
    {
        buffer[i + 1] = japanese_susume[i];
    }

    I2C_MasterSendData(
        pOLEDHandle->pI2CHandle,
        buffer,
        33,
        pOLEDHandle->I2C_Address,
        I2C_DISABLE_SR
    );
}



