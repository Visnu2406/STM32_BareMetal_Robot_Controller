/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Visnu Muthuraman
 * @brief          : Main program body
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


#define RCC_BASE_ADDR		0x40023800UL

#define RCC_CFGR_OFFSET		0x08UL

#define RCC_CFGR			(RCC_BASE_ADDR + RCC_CFGR_OFFSET)

#define GPIOA_BASE_ADDR     0x40020000UL




int main(void)
{

	uint32_t *pRccCfgr = (uint32_t*) RCC_CFGR;

	//1. Configure the RCC_CFGR MCO1 bit fields to select HSI as clock source

	*pRccCfgr &= ~(3 << 21);	// clear bits 21 and 22 ->  00 = HSI clock source enabled



	//2. Configure PA8 to AFo mode to behave as MCO1 signal


	//2a. Enable the peripheral clock for GPIOA peripheral

	uint32_t *pRCCAhb1Enr = (uint32_t*)(RCC_BASE_ADDR + 0x30);    // pointer variable to store address of RCC_AHB1ENR

	*pRCCAhb1Enr |= (1 << 0);	// Enable GPIOA peripheral clock


	//2b. Configure the mode of GPIOA pin 8 as alternate function mode

	uint32_t *pGPIOAModeReg = (uint32_t*)(GPIOA_BASE_ADDR + 0x00);    // pointer variable to store address of GPIOA_MODER

	*pGPIOAModeReg &= ~(0x3 << 16);	// clear bits [17:16] for MODER8 (since we are using PA8)

	*pGPIOAModeReg |= (0x2 << 16);	// set bits [17:16] to 10 -> Alternate Function Mode


	//2c. Configure the alternate function register to set the mode 0 for PA8

	uint32_t *pGPIOAAltFuncHighReg = (uint32_t*)(GPIOA_BASE_ADDR + 0x24);	// pointer variable to store address of GPIOA_AFRH (GPIO alternate function high register)

	*pGPIOAAltFuncHighReg &= ~(0xF << 0);



    /* Loop forever */
	for(;;);
}
