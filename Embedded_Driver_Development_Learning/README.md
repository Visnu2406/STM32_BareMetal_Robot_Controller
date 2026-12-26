# Embedded Driver Development Learning

This folder is a sandbox for smaller, focused exercises exploring how specific
STM32F446RE peripherals and debug features work at the register level —
separate from the main week-by-week peripheral driver refresher
(`Week1_UART_Polling`, etc.) in the rest of this repo.

Each subfolder is one self-contained topic: a short piece of register-level
code plus notes on what it demonstrates and what I actually learned building it.

## Topics so far

- [`MCO1_Clock_Output`](./MCO1_Clock_Output) — routing the HSI clock out on PA8
  via MCO1, and verifying it with a logic analyzer. Also the entry point into
  learning how SWO/ITM debug tracing works on the Cortex-M4 (how `printf`-style
  output gets off the chip with no display attached).
