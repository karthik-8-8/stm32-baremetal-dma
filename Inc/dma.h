#ifndef DMA_H
#define DMA_H

#include "stm32f401_baremetal.h"
#include "uart.h"

void DMA_Init(void);
typedef enum
{
    DMA_OK,
    DMA_ERROR,
    DMA_TIMEOUT
} DMA_Status_t;

DMA_Status_t DMA_MemoryToMemory(uint32_t *source,
                                uint32_t *destination,
                                uint16_t length);

void DMA1_UART_TX_Init(void);

DMA_Status_t DMA1_UART_Transmit(
    const uint8_t *data,
    uint16_t length
);

void DMA1_UART_RX_Init(void);
DMA_Status_t DMA1_UART_Receive(uint8_t *data,uint16_t length);

void DMA1_UART_RX_Circular_Init(void);
void DMA1_UART_ReceiveCircular_Start(uint8_t *buffer, uint16_t size);
void DMA1_UART_ReceiveCircular_Stop(void);

void DMA1_UART_TX_Interrupt_Init(void);
DMA_Status_t DMA1_UART_Transmit_IT(const uint8_t *data, uint16_t length);
uint8_t DMA1_UART_TX_IsComplete(void);

#endif
