#include "stm32f401_baremetal.h"
#include "dma.h"

int main(void)
{
    const uint8_t message[] = "HELLO FROM DMA INTERRUPT TX\r\n";

    SystemClock_Config();
    USART2_Init();

    DMA1_UART_TX_Interrupt_Init();

    USART2_WriteString("DMA INTERRUPT TX TEST\r\n");

    if(DMA1_UART_Transmit_IT(message, sizeof(message) - 1U) != DMA_OK)
    {
        USART2_WriteString("DMA START FAILED\r\n");

        while(1);
    }

    // CPU waits for DMA interrupt notification
    while(DMA1_UART_TX_IsComplete() == 0U);

    if(DMA1_UART_TX_IsComplete() == 2U)
    {
        USART2_WriteString("DMA INTERRUPT TX FAILED\r\n");

        while(1);
    }

    // DMA completion means the data reached USART2_DR.
    // Wait until the final UART bit physically leaves the TX pin.
    while(!(USART2_SR & (1U << 6U)));

    USART2_WriteString("DMA INTERRUPT TX PASSED\r\n");

    while(1);
}
