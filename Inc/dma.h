#ifndef DMA_H
#define DMA_H

#include "stm32f401_baremetal.h"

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








#endif
