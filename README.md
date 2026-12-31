STM32 Bare-Metal DMA Driver



Overview



This project implements a Direct Memory Access (DMA) driver for the STM32F401RE microcontroller using direct register-level programming in C.



The objective is to understand DMA configuration, memory transfers, peripheral communication, circular mode and interrupt-based transfer completion without using STM32 HAL libraries.



Hardware



\- Microcontroller: STM32F401RE

\- Development Board: NUCLEO-F401RE

\- Architecture: ARM Cortex-M4

\- System Clock: 84 MHz

\- UART: USART2

\- UART Pins: PA2 (TX), PA3 (RX)

\- UART Baud Rate: 115200

\- Development Environment: STM32CubeIDE

\- Programming Approach: Bare-metal register-level programming



DMA Controller Overview



The STM32F401RE contains two DMA controllers:



\- DMA1

\- DMA2



Each controller supports multiple streams. A stream is configured to transfer data between memory and peripherals or between memory locations.



This project uses:



\- DMA2 Stream 0 for memory-to-memory transfers.

\- DMA1 Stream 6, Channel 4 for USART2 transmission.

\- DMA1 Stream 5, Channel 4 for USART2 reception.



Implemented Features



1\. Memory-to-Memory Transfer



DMA2 Stream 0 is configured to transfer data between two memory arrays.



Configuration:



\- Direction: Memory-to-memory

\- Peripheral increment: Enabled

\- Memory increment: Enabled

\- Peripheral data size: 32-bit

\- Memory data size: 32-bit

\- Priority: Medium

\- FIFO: Enabled



The source array is transferred into the destination array without manually copying individual elements using the CPU.



The transfer-complete and error flags are checked to determine the transfer status.



2\. UART Transmission Using DMA



DMA1 Stream 6, Channel 4 is configured to transmit data through USART2.



Configuration:



\- Direction: Memory-to-peripheral

\- Peripheral: USART2 data register

\- Peripheral increment: Disabled

\- Memory increment: Enabled

\- Peripheral data size: 8-bit

\- Memory data size: 8-bit

\- Mode: Normal

\- FIFO: Disabled



The DMA controller transfers bytes from the memory buffer to USART2\_DR.



The USART2 DMAT request enables DMA-based transmission.



After DMA transfer completion, the USART transmission-complete flag is checked to ensure that the final byte has physically left the TX pin.



3\. UART Reception Using DMA — Normal Mode



DMA1 Stream 5, Channel 4 is configured to receive USART2 data into a memory buffer.



Configuration:



\- Direction: Peripheral-to-memory

\- Peripheral: USART2 data register

\- Peripheral increment: Disabled

\- Memory increment: Enabled

\- Peripheral data size: 8-bit

\- Memory data size: 8-bit

\- Mode: Normal

\- FIFO: Disabled



The USART2 DMAR request enables DMA-based reception.



The receiver transfers a fixed number of bytes into the destination buffer.



After the requested number of bytes is received, the DMA stream is stopped.



4\. UART Reception Using DMA — Circular Mode



DMA1 Stream 5, Channel 4 is also configured for circular reception.



Configuration:



\- Direction: Peripheral-to-memory

\- Circular mode: Enabled

\- Memory increment: Enabled

\- Peripheral increment: Disabled

\- Peripheral data size: 8-bit

\- Memory data size: 8-bit

\- FIFO: Disabled



In circular mode, the DMA controller automatically reloads the transfer count after reaching zero and starts writing from the beginning of the memory buffer.



This allows continuous reception without manually restarting the DMA stream after every transfer.



Hardware test:



\- Buffer size: 8 bytes

\- Transmitted data: ABCDEFGHIJKL

\- Final buffer contents: IJKLEFGH



The result confirms that the DMA controller wraps around and overwrites previously received data when the buffer becomes full.



5\. UART Transmission Using DMA Interrupt



DMA1 Stream 6, Channel 4 is configured to generate an interrupt when the transfer completes.



Interrupt configuration:



\- TCIE: Transfer complete interrupt enabled

\- TEIE: Transfer error interrupt enabled

\- DMEIE: Direct mode error interrupt enabled

\- NVIC: DMA1 Stream 6 interrupt enabled



The interrupt handler is:



DMA1\_Stream6\_IRQHandler()



The handler checks the DMA status flags, clears the relevant flags, disables the DMA request and updates the transfer status.



The main program checks the completion status instead of continuously polling the DMA transfer-complete hardware flag.



After the DMA interrupt reports completion, USART2 TC is checked to ensure that transmission is physically finished.



Register Configuration



Important registers used in this project:



RCC\_AHB1ENR

Enables the DMA controller clocks.



DMA2\_S0CR

Configures DMA2 Stream 0 operation.



DMA2\_S0NDTR

Specifies the number of data items to transfer.



DMA2\_S0PAR

Stores the source address for the memory-to-memory transfer.



DMA2\_S0M0AR

Stores the destination memory address.



DMA2\_S0FCR

Configures the DMA FIFO.



DMA2\_LISR

Contains DMA2 low-stream status flags.



DMA2\_LIFCR

Clears DMA2 low-stream interrupt flags.



DMA1\_S5CR

Configures DMA1 Stream 5 for USART2 reception.



DMA1\_S5NDTR

Specifies the number of bytes to receive.



DMA1\_S5PAR

Stores the USART2 data register address.



DMA1\_S5M0AR

Stores the receive buffer address.



DMA1\_S6CR

Configures DMA1 Stream 6 for USART2 transmission.



DMA1\_S6NDTR

Specifies the number of bytes to transmit.



DMA1\_S6PAR

Stores the USART2 data register address.



DMA1\_S6M0AR

Stores the transmit buffer address.



DMA1\_HISR

Contains DMA1 high-stream status flags.



DMA1\_HIFCR

Clears DMA1 high-stream interrupt flags.



USART2\_CR3

Enables DMA transmission and reception requests.



USART2\_SR

Contains USART status flags, including transmission complete.



Project Structure



STM32-Bare-Metal-Drivers/

|

|-- DMA/

|   |-- Inc/

|   |   |-- dma.h

|   |

|   |-- Src/

|       |-- dma.c

|       |-- main.c

|

|-- stm32f401\_baremetal.h



Testing and Verification



All five DMA experiments were tested on the NUCLEO-F401RE development board.



Verified experiments:



1\. Memory-to-memory transfer — Passed

2\. UART DMA transmission — Passed

3\. UART DMA reception in normal mode — Passed

4\. UART DMA reception in circular mode — Passed

5\. UART DMA transmission using interrupts — Passed



UART communication was verified using a serial terminal through COM3 at 115200 baud, 8 data bits, no parity and 1 stop bit.



Learning Outcomes



\- DMA controller architecture and stream configuration.

\- Peripheral and memory address configuration.

\- Data size and memory increment configuration.

\- Normal and circular transfer modes.

\- DMA status and error flags.

\- UART communication using DMA.

\- DMA transfer-complete interrupts.

\- NVIC interrupt configuration.

\- Difference between DMA transfer completion and UART transmission completion.



Development Approach



This driver was developed using direct register access without STM32 HAL libraries.



The implementation focuses on understanding the hardware registers, DMA transfer flow, peripheral request generation and interrupt handling at the microcontroller level.

