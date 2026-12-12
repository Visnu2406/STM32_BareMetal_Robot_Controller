/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Visnu Muthuraman
 * @brief          : UART Driver (polling method): pure bare-metal
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

#include <stdint.h>
#include <stdio.h>

// base address of peripherals
#define RCC_BASE 			0x40023800UL
#define GPIOA_BASE			0x40020000UL
#define USART2_BASE			0x40004400UL


// each register = dereferenced pointer to (BASE + offset);
// FORMAT = *(volatile uint32_t*)(BASE + offset) — name acts directly as the register's value (read/write), no extra * needed at point of use
/*
 * Why volatile + pointer + dereference, all together:
 * - pointer: a peripheral register lives at a fixed hardware address,
 *   not a normal variable - a pointer lets us treat that address as
 *   something we can read from / write to directly.
 * - volatile: the value at that address can change outside our own
 *   code's control (we write to it, or hardware changes it on its own) -
 *   this stops the compiler from caching/optimizing away reads or writes.
 * - dereference (*): actually reaches the value stored at that address,
 *   instead of just holding the address itself - this is what lets the
 *   macro name act like a normal variable wherever it's used.
*/
#define RCC_AHB1ENR 	*(volatile uint32_t*) (RCC_BASE + 0x30)
#define RCC_APB1ENR		*(volatile uint32_t*) (RCC_BASE + 0x40)
#define GPIOA_MODER		*(volatile uint32_t*) (GPIOA_BASE + 0x00)
#define GPIOA_AFRL		*(volatile uint32_t*) (GPIOA_BASE + 0x20)
#define USART2_BRR		*(volatile uint32_t*) (USART2_BASE + 0x08)
#define USART2_CR1		*(volatile uint32_t*) (USART2_BASE + 0x0C)
#define USART2_SR		*(volatile uint32_t*) (USART2_BASE + 0x00)
#define USART2_DR		*(volatile uint32_t*) (USART2_BASE + 0x04)





int main(void)
{

	RCC_AHB1ENR |= (1U << 0);	// Enabling the GPIOA clock (clock gating) -> to save power so we have to enable the clock
	RCC_APB1ENR |= (1U << 17);	// Enabling the USART2 Peripheral clock -> this way that USART2 can be active and not "powered off"

	// Each pin has a role it can do: Input (00), Output (01), Alternate Function (Peripheral stuff, 10), Analog (11)
	// We are using USART2 which is a alternate function
	//PA2 (USART2_TX)
	GPIOA_MODER &= ~(3U << 4);	// clear bits 5:4 first -> MODER2 (RM0390 Reference Manual)
	GPIOA_MODER |= (2U << 4);	// set bits 5:4 to 10 (AF mode)

	// PA3 (USART2_RX)
	GPIOA_MODER &= ~(3U << 6);	// clear bits 7:6 first -> MODER3 (RM0390 Reference Manual)
	GPIOA_MODER |= (2U << 6);	// set bits 7:6 to 10 (AF mode)

	// AFR (Alternate function register where USART2TX & RX is in) -> USART2TX and RX lie in AF7 register and the AFRL function selection for AF7 is 0111 = 7
	// PA2 -> AFRL2 (bits 11:8)
	GPIOA_AFRL &= ~(15U << 8);
	GPIOA_AFRL |= (7U << 8);

	// PA3 -> AFRL3 (bits 15:12)
	GPIOA_AFRL &= ~(15U << 12);
	GPIOA_AFRL |= (7U << 12);

	// USART2_BRR -> sets the baud rate divider so TX/RX both run at 115200 baud
	// USARTDIV = f_CK / (16 x baud), using OVER8=0 (16x over sampling)
	// f_CK = 16,000,000 Hz (default HSI), baud = 115200 -> USARTDIV = 16,000,000 / (16 x 115200) ≈ 8.68
	// Integer part (DIV_Mantissa) = 8, fractional part = 0.68 x 16 ≈ 10.88 -> rounds to 11 (DIV_Fraction)
	// BRR = (DIV_Mantissa << 4) | DIV_Fraction = (8 << 4) | 11 = 139 = 0x8B
	// RM0390 Reference Manual, §25.4.4 (Equation 1), p.787; 25.6.3 "USART_BRR," p.817
	USART2_BRR = 0x8B;

	// USART2_CR1 -> This is USART's control register essentially the on/off switch for USART itself: "I'm actually running now, and here's what I'm allowed to do"
	// This separate from RCC & GPIO
	// For polling only 3 bits matter
	//		- UE (USART Enable): bit 13 -> Master switch for the whole peripheral
	//		- TE (Transmitter Enable): bit 3-> Turns the transmit half on
	//		- RE (Receiver Enable): bit 2 -> Turns the receive half on
	USART2_CR1 |= (1U << 13 | 1U << 3 | 1U << 2);



	const char *tx_data = "Hello World!";   // message to transmit, fixed/read-only for now
	uint8_t rx_data;                        // holds one received byte (DR only needs 9 bits, uint8_t is close to tight)

	/* Loop forever */
	while(1){

	    // TX: walk through tx_data one character at a time until the null terminator
	    for(int i = 0; tx_data[i] != '\0'; i++){
	        // wait for TXE (SR bit 7) to be 1 -> buffer empty, ready for a new byte
	        while ((USART2_SR & (1U << 7)) == 0){
	            // empty on purpose -- just spin, re-checking, until hardware sets TXE
	        }
	        // TXE is 1 now -> write this character; hardware clears TXE automatically on this write
	        USART2_DR = tx_data[i];
	    }

	    // RX: no for loop here -- unlike TX, we don't know ahead of time how many bytes are coming
	    // wait for RXNE (SR bit 5) to be 1 -> a byte has fully arrived and is ready to read
	    while((USART2_SR & (1U << 5)) == 0){
	        // empty on purpose -- just spin, re-checking, until hardware sets RXNE
	    }
	    // RXNE is 1 now -> read the byte; hardware clears RXNE automatically on this read
	    rx_data = USART2_DR;

	    // non-blocking RX check: unlike the while-based wait, this doesn't stop TX from running
	    // if RXNE (bit 5) is already 1 -> a byte has arrived -> read it
	    // if not ready yet, just skip this pass entirely and keep going (no waiting)
	    /*
	    if ((USART2_SR & (1U << 5)) != 0){
	        rx_data = USART2_DR;   // reading DR also clears RXNE automatically, same as before
	    }
	    */

	}
}
