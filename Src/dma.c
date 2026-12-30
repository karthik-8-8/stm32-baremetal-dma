#include "dma.h"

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

	while(!(DMA2_LISR & (1U<<5U)))
	{
		uint32_t timeout = 1000000U;

		while(!(DMA2_LISR & (1U<<5U)))
		{
			if(DMA2_LISR & ((1U<<3U) | (1U<<2U) | (1U<<0U)))
			{
				DMA2_S0CR &= ~(1U<<0U);

				while(DMA2_S0CR & (1U<<0U))
				{
				}

				return DMA_ERROR;
			}

			if(timeout-- == 0U)
			{
				DMA2_S0CR &= ~(1U<<0U);

				while(DMA2_S0CR & (1U<<0U))
				{
				}

				return DMA_TIMEOUT;
			}
		}
	}

	DMA2_S0CR &= ~(1U<<0U); // stream disable

	while(DMA2_S0CR & (1U<<0U))
	    {
	    }

	    return DMA_OK;

}
