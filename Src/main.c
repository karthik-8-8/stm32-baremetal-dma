#include "dma.h"
#include "uart.h"
uint32_t source[5] =
{
    10, 20, 30, 40, 50
};

uint32_t destination[5] = {0};

int main(void)
{
	SystemClock_Config();
	USART2_Init();
    DMA_Init();

    DMA_Status_t status;

    USART2_WriteString("DMA MEMORY COPY TEST");

    status = DMA_MemoryToMemory(source, destination, 5U);

    if(status == DMA_OK)
    {
        uint8_t pass = 1U;

        for(uint8_t i = 0; i < 5U; i++)
        {
            if(source[i] != destination[i])
            {
                pass = 0U;
                break;
            }
        }

        if(pass)
        {
        	USART2_WriteString("\r\nDMA TEST PASSED");
            // DMA TEST PASSED
        }
        else
        {
        	USART2_WriteString("\r\nDMA TEST FAILED");
            // DMA TEST FAILED
        }
    }
    else
    {
        USART2_WriteString("\r\nDMA TRANSFER ERROR");
    }
    while(1)
    {
    }
}
