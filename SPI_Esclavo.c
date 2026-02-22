#include <Pantalla.h>
#include <string.h>
#include <stdlib.h>
#include <built_in.h>
#include <stdio.h>
#include <math.h>
#include <time.h>


char buffer;
char texto[] = "Hola, como estas?.";
unsigned short i = 0;

void Proceso(void);

void main() {
    GPIO_Analog_Input(&GPIOA_BASE, _GPIO_PINMASK_0);
    GPIO_Config(&GPIOA_BASE, _GPIO_PINMASK_0, _GPIO_CFG_MODE_ANALOG | _GPIO_CFG_PULL_NO);

    InitPantalla();
    TFT_Init_ILI9341_8bit(240, 320);
    TFT_Fill_Screen(CL_BLACK);


    SPI1_Init_Advanced(
        _SPI_FPCLK_DIV64,
        _SPI_MASTER |
        _SPI_8_BIT |
        _SPI_CLK_IDLE_LOW |
        _SPI_FIRST_CLK_EDGE_TRANSITION |
        _SPI_MSB_FIRST |
        _SPI_SS_DISABLE |
        _SPI_SSM_ENABLE |
        _SPI_SSI_1,
        &_GPIO_MODULE_SPI1_PA567
    );

    while (1) {

        for (i = 0; i < strlen(texto); i++) {
            buffer = texto[i];
            SPI1_Write(buffer);
            Delay_ms(50);
        }

        // Mostrar mensaje en la pantalla TFT
        Proceso();
        Delay_ms(1000);
    }
}

void Proceso(void) {
    TFT_Set_Font(TFT_defaultFont, CL_WHITE, FO_HORIZONTAL);
    TFT_Write_Text("Mensaje enviado:", 20, 120);
    TFT_Write_Text(texto, 20, 150);  // Mostrar el texto que se envió
}
