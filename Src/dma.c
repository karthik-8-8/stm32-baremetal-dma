#include "dma.h"
#include <stddef.h>

static volatile uint8_t DMA_TX_Complete = 0;
static volatile uint8_t DMA_TX_Error = 0;


void DMA_Init(void)
{

	RCC_AHB1ENR |= (1U<<22U);// DMA2 CLK enable
	(void)RCC_AHB1ENR;

	DMA2_S0CR &= ~(1U<<0U); // stream disable
	while(DMA2_S0CR & (1U<<0U))
	{
	    // Wait until stream is disabled
	}

	DMA2_S0CR &=~(1U<<8U);//circular mode disabled
	DMA2_S0CR = (DMA2_S0CR & ~(3U<<6U))|(1U<<7U); // memory to memory
	DMA2_S0CR |= (1U<<9U); // peripheral pointer increment mode
	DMA2_S0CR |=(1U<<10U); // Memory pointer increment mode
	DMA2_S0CR = (DMA2_S0CR & ~(3U<<13U))|(1U<<14U); // Memory data size 32 bit;
	DMA2_S0CR = (DMA2_S0CR & ~(3U<<11U))|(1U<<12U); // peripheral data size 32 bit
	DMA2_S0CR = (DMA2_S0CR & ~(3U<<16U))|(1U<<16U);//priority level medium
	DMA2_S0CR = (DMA2_S0CR & ~(7U<<25U)); //000 channel 0 is selected
	DMA2_S0FCR |=(3U<<0U); // full FIFO
	DMA2_S0FCR |=(1U<<2U); //FIFO enable
}

DMA_Status_t DMA_MemoryToMemory(uint32_t *source,
                        uint32_t *destination,
                        uint16_t length)
{
	if(source ==0 || destination ==0 || length==0)
		return DMA_ERROR;

	DMA2_S0CR &= ~(1U<<0U); // stream disable
	while(DMA2_S0CR & (1U<<0U))
	{
	    // Wait until stream is disabled
	}

	DMA2_LIFCR =((1<<5)|(1<<4)|(1<<3)|(1<<2)|(1<<0)); // clear previous flags

	DMA2_S0NDTR	=length;
	DMA2_S0PAR =(uint32_t)source;
	DMA2_S0M0AR =(uint32_t) destination;

	DMA2_S0CR |=(1U<<0U); // stream enable

	uint32_t timeout = 1000000U;

	while(!(DMA2_LISR & (1U << 5U)))
	{
	    if(DMA2_LISR & ((1U << 3U) |
	                    (1U << 2U) |
	                    (1U << 0U)))
	    {
	        DMA2_S0CR &= ~(1U << 0U);

	        while(DMA2_S0CR & (1U << 0U));

	        return DMA_ERROR;
	    }

	    if(timeout-- == 0U)
	    {
	        DMA2_S0CR &= ~(1U << 0U);

	        while(DMA2_S0CR & (1U << 0U));

	        return DMA_TIMEOUT;
	    }
	}
	DMA2_S0CR &= ~(1U<<0U); // stream disable

	while(DMA2_S0CR & (1U<<0U))
	    {
	    }

	    return DMA_OK;

}
void DMA1_UART_TX_Init(void)
{
    // Enable DMA1 clock
    RCC_AHB1ENR |= (1U << 21U);

    (void)RCC_AHB1ENR;

    // Disable Stream 6
    DMA1_S6CR &= ~(1U << 0U);

    while(DMA1_S6CR & (1U << 0U))
    {
    }

    // Select Channel 4
    DMA1_S6CR &= ~(7U << 25U);
    DMA1_S6CR |=  (4U << 25U);

    // Memory-to-peripheral
    DMA1_S6CR &= ~(3U << 6U);
    DMA1_S6CR |=  (1U << 6U);

    // Peripheral increment disabled
    DMA1_S6CR &= ~(1U << 9U);

    // Memory increment enabled
    DMA1_S6CR |= (1U << 10U);

    // Peripheral data size: 8-bit
    DMA1_S6CR &= ~(3U << 11U);

    // Memory data size: 8-bit
    DMA1_S6CR &= ~(3U << 13U);

    // Normal mode
    DMA1_S6CR &= ~(1U << 8U);

    // Medium priority
    DMA1_S6CR &= ~(3U << 16U);
    DMA1_S6CR |=  (1U << 16U);

    // Disable FIFO: direct mode
    DMA1_S6FCR &= ~(1U << 2U);
}

DMA_Status_t DMA1_UART_Transmit(
    const uint8_t *data,
    uint16_t length)
{
    if(data == NULL || length == 0U)
    {
        return DMA_ERROR;
    }

    // Disable stream
    DMA1_S6CR &= ~(1U << 0U);

    while(DMA1_S6CR & (1U << 0U))
    {
    }

    // Clear Stream 6 flags in HISR
    DMA1_HIFCR =
        (1U << 21U) |
        (1U << 20U) |
        (1U << 19U) |
        (1U << 18U) |
        (1U << 16U);

    // Number of bytes
    DMA1_S6NDTR = length;

    // USART2 data register address
    DMA1_S6PAR = (uint32_t)&USART2_DR;

    //RAM source address
    DMA1_S6M0AR = (uint32_t)data;

    //Enable USART2 DMA transmitter request
    USART2_CR3 |= (1U << 7U);

    // Enable stream
    DMA1_S6CR |= (1U << 0U);

    uint32_t timeout = 1000000U;

    while(!(DMA1_HISR & (1U << 21U))) // Transfer complete flag
    {
        // Transfer error flags
        if(DMA1_HISR &
           ((1U << 19U) | (1U << 18U) | (1U << 16U)))
        {
            DMA1_S6CR &= ~(1U << 0U);

            while(DMA1_S6CR & (1U << 0U))
            {
            }

            USART2_CR3 &= ~(1U << 7U);

            return DMA_ERROR;
        }

        if(timeout-- == 0U)
        {
            DMA1_S6CR &= ~(1U << 0U);

            while(DMA1_S6CR & (1U << 0U))
            {
            }

            USART2_CR3 &= ~(1U << 7U);

            return DMA_TIMEOUT;
        }
    }

    // Disable DMA request
    USART2_CR3 &= ~(1U << 7U);

    // Wait until UART finishes the final transmission
    while(!(USART2_SR & (1U << 6U)))
    {
    }

    // Disable stream
    DMA1_S6CR &= ~(1U << 0U);

    while(DMA1_S6CR & (1U << 0U))
    {
    }

    return DMA_OK;
}

void DMA1_UART_RX_Init(void)
{

	RCC_AHB1ENR |=(1U<<21U); //DMA1 clock

	DMA1_S5CR &=~(1U <<0U); // disable stream 5 before configuration

	while(DMA1_S5CR & (1U<< 0U)); // wait till stream resets

    //Select Channel 4
	DMA1_S5CR &= ~(7U << 25U);
	DMA1_S5CR |=  (4U << 25U);

	// Peripheral to memory: DIR = 00
	DMA1_S5CR &= ~(3U << 6U);

	// Peripheral increment disabled
	DMA1_S5CR &= ~(1U << 9U);

	// Memory increment enabled
	DMA1_S5CR |= (1U << 10U);

	// Peripheral size = 8 bits
	DMA1_S5CR &= ~(3U << 11U);

	// Memory size = 8 bits */
	DMA1_S5CR &= ~(3U << 13U);

	// Medium priority
	DMA1_S5CR &= ~(3U << 16U);
	DMA1_S5CR |=  (1U << 16U);

	// Normal mode
	DMA1_S5CR &= ~(1U << 8U);

	// Direct mode: FIFO disabled */
	DMA1_S5FCR &= ~(1U << 2U);
}
DMA_Status_t DMA1_UART_Receive(uint8_t *data, uint16_t length)
{
    uint32_t timeout = 50000000U;

    if(data == NULL || length == 0U)
    {
        return DMA_ERROR;
    }

    // Ensure Stream 5 is disabled
    DMA1_S5CR &= ~(1U << 0U);

    while(DMA1_S5CR & (1U << 0U));

    // Clear previous flags
    DMA1_LIFCR = (1U << 6U)  |
                 (1U << 8U)  |
                 (1U << 9U)  |
                 (1U << 10U) |
                 (1U << 11U);

    // Number of bytes to receive
    DMA1_S5NDTR = length;

    // USART2 data register address
    DMA1_S5PAR = (uint32_t)&USART2_DR;

    // Destination buffer
    DMA1_S5M0AR = (uint32_t)data;

    // Enable USART2 DMA receiver request
    USART2_CR3 |= (1U << 6U);

    // Enable DMA Stream 5
    DMA1_S5CR |= (1U << 0U);

    // Wait for transfer complete or error
    while(DMA1_S5NDTR != 0U)
    {
        if(DMA1_LISR & ((1U << 6U) |
                        (1U << 8U) |
                        (1U << 9U)))
        {
            USART2_WriteString("\r\nDMA HARDWARE ERROR\r\n");

            USART2_CR3 &= ~(1U << 6U);
            DMA1_S5CR &= ~(1U << 0U);

            while(DMA1_S5CR & (1U << 0U));

            return DMA_ERROR;
        }

        if(timeout-- == 0U)
        {
            USART2_WriteString("\r\nRX TIMEOUT\r\n");

            USART2_CR3 &= ~(1U << 6U);
            DMA1_S5CR &= ~(1U << 0U);

            while(DMA1_S5CR & (1U << 0U));

            return DMA_TIMEOUT;
        }
    }
    // Disable DMA request
    USART2_CR3 &= ~(1U << 6U);

    // Disable DMA stream
    DMA1_S5CR &= ~(1U << 0U);

    while(DMA1_S5CR & (1U << 0U));

    // Clear completion flag
    DMA1_LIFCR = (1U << 11U);

    return DMA_OK;
}

void DMA1_UART_RX_Circular_Init(void)
{
    // Enable DMA1 clock
    RCC_AHB1ENR |= (1U << 21U);

    // Disable Stream 5 before configuration
    DMA1_S5CR &= ~(1U << 0U);

    while(DMA1_S5CR & (1U << 0U));

    // Clear all Stream 5 interrupt flags
    DMA1_LIFCR = (1U << 6U)  |
                 (1U << 8U)  |
                 (1U << 9U)  |
                 (1U << 10U) |
                 (1U << 11U);

    // Channel 4: USART2_RX
    // Peripheral-to-memory
    // Memory increment enabled
    // Circular mode enabled
    // 8-bit peripheral and memory data size
    // Medium priority
    DMA1_S5CR = (4U << 25U) |
                (1U << 10U) |
                (1U << 8U)  |
                (1U << 16U);

    // Direct mode
    DMA1_S5FCR = 0U;
}


void DMA1_UART_ReceiveCircular_Start(uint8_t *buffer, uint16_t size)
{
    // Disable stream before changing its registers
    DMA1_S5CR &= ~(1U << 0U);

    while(DMA1_S5CR & (1U << 0U));

    // Configure transfer
    DMA1_S5PAR = (uint32_t)(uintptr_t)&USART2_DR;
    DMA1_S5M0AR = (uint32_t)(uintptr_t)buffer;
    DMA1_S5NDTR = size;

    // Enable USART2 DMA receiver request
    USART2_CR3 |= (1U << 6U);

    // Start DMA
    DMA1_S5CR |= (1U << 0U);
}


void DMA1_UART_ReceiveCircular_Stop(void)
{
    // Disable USART2 DMA receiver request
    USART2_CR3 &= ~(1U << 6U);

    // Disable DMA Stream 5
    DMA1_S5CR &= ~(1U << 0U);

    while(DMA1_S5CR & (1U << 0U));
}

void DMA1_UART_TX_Interrupt_Init(void)
{
    // Configure DMA1 Stream 6 using the existing TX configuration
    DMA1_UART_TX_Init();

    // Disable Stream 6 before modifying interrupt settings
    DMA1_S6CR &= ~(1U << 0U);

    while(DMA1_S6CR & (1U << 0U));

    // Enable transfer complete interrupt
    DMA1_S6CR |= (1U << 4U);

    // Enable transfer error interrupt
    DMA1_S6CR |= (1U << 2U);

    // Enable direct mode error interrupt
    DMA1_S6CR |= (1U << 1U);

    // Enable DMA1 Stream 6 interrupt in NVIC
    // DMA1 Stream 6 IRQ number = 17
    NVIC_ISER0 |= (1U << 17U);
}

DMA_Status_t DMA1_UART_Transmit_IT(const uint8_t *data, uint16_t length)
{
    if(data == NULL || length == 0U)
    {
        return DMA_ERROR;
    }

    // Disable Stream 6
    DMA1_S6CR &= ~(1U << 0U);

    while(DMA1_S6CR & (1U << 0U));

    // Reset status flags
    DMA_TX_Complete = 0;
    DMA_TX_Error = 0;

    // Clear previous DMA interrupt flags
    DMA1_HIFCR = (1U << 16U) |
                 (1U << 18U) |
                 (1U << 19U) |
                 (1U << 21U);

    // Configure transfer
    DMA1_S6PAR = (uint32_t)&USART2_DR;
    DMA1_S6M0AR = (uint32_t)data;
    DMA1_S6NDTR = length;

    // Enable USART2 DMA transmitter request
    USART2_CR3 |= (1U << 7U);

    // Start DMA transfer
    DMA1_S6CR |= (1U << 0U);

    return DMA_OK;
}

void DMA1_Stream6_IRQHandler(void)
{
    uint32_t status = DMA1_HISR;

    // Check transfer errors
    if(status & ((1U << 19U) |
                 (1U << 18U) |
                 (1U << 16U)))
    {
        // Clear all error flags
        DMA1_HIFCR = (1U << 19U) |
                     (1U << 18U) |
                     (1U << 16U);

        USART2_CR3 &= ~(1U << 7U);

        DMA1_S6CR &= ~(1U << 0U);

        DMA_TX_Error = 1;
    }
    // Check transfer complete
    else if(status & (1U << 21U))
    {
        // Clear transfer complete flag
        DMA1_HIFCR = (1U << 21U);

        USART2_CR3 &= ~(1U << 7U);

        DMA1_S6CR &= ~(1U << 0U);

        DMA_TX_Complete = 1;
    }
}
uint8_t DMA1_UART_TX_IsComplete(void)
{
    if(DMA_TX_Error)
    {
        return 2U;
    }

    return DMA_TX_Complete;
}
