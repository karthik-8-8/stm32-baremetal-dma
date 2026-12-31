#include "stm32f401_baremetal.h"
#include "dma.h"
#include <stdint.h>

int main(void)
{
    uint8_t rx_data[5] = {0};

    SystemClock_Config();

    USART2_Init();

    DMA1_UART_RX_Init();

    USART2_WriteString("\r\nDMA UART RX TEST\r\n");
    USART2_WriteString("Type exactly HELLO (5 characters): ");

    DMA_Status_t status = DMA1_UART_Receive(rx_data, 5U);

    if(status == DMA_OK)
    {
        USART2_WriteString("\r\nReceived: ");

        for(uint8_t i = 0; i < 5U; i++)
        {
            USART2_WriteChar(rx_data[i]);
        }

        if(rx_data[0] == 'H' &&
           rx_data[1] == 'E' &&
           rx_data[2] == 'L' &&
           rx_data[3] == 'L' &&
           rx_data[4] == 'O')
        {
            USART2_WriteString("\r\nDMA UART RX PASSED\r\n");
        }
        else
        {
            USART2_WriteString("\r\nDMA UART RX DATA FAILED\r\n");
        }
    }
    else
    {
        USART2_WriteString("\r\nDMA UART RX FAILED\r\n");
    }

    while(1);
}
