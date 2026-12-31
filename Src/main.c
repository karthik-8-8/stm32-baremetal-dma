#include "dma.h"
#include "uart.h"

uint8_t message[] = "\r\nHELLO FROM DMA1 UART TX\r\n";

int main(void)
{
    SystemClock_Config();

    USART2_Init();

    DMA_Init();

    DMA1_UART_TX_Init();

    USART2_WriteString("\r\nDMA1 UART TEST START");

    DMA_Status_t status;

    status = DMA1_UART_Transmit(
        message,
        sizeof(message) - 1U
    );

    if(status == DMA_OK)
    {
        USART2_WriteString("\r\nDMA1 UART TX PASSED");
    }
    else if(status == DMA_TIMEOUT)
    {
        USART2_WriteString("\r\nDMA1 UART TX TIMEOUT");
    }
    else
    {
        USART2_WriteString("\r\nDMA1 UART TX ERROR");
    }

    while(1)
    {
    }
}
