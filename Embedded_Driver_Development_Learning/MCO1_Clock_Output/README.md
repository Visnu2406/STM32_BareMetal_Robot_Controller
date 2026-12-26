# MCO1 Clock Output (PA8)

Configures the STM32F446RE's **MCO1** (Microcontroller Clock Output 1) to route
the internal HSI oscillator out onto pin **PA8**, so it can be observed
directly on a logic analyzer (Digilent Analog Discovery 3 / WaveForms) instead
of just trusting the datasheet that the clock is running.

## What the code does

1. **`RCC_CFGR` MCO1 bits [22:21]** — cleared to `00`, which selects **HSI** as
   the MCO1 clock source (the reset/default option, set explicitly here for
   clarity).
2. **`RCC_AHB1ENR` bit 0** — enables the peripheral clock for **GPIOA**.
   Nothing on GPIOA can be configured or do anything until this bit is set —
   the peripheral is otherwise completely unpowered.
3. **`GPIOA_MODER` bits [17:16]** — set to `10`, which puts pin **PA8** into
   **Alternate Function** mode (instead of plain input/output), since MCO1
   isn't a regular GPIO signal.
4. **`GPIOA_AFRH`** — the alternate-function selector for PA8 is cleared to
   **AF0**, which is the alternate function that maps to MCO1 on this pin.

After that, the code just sits in an infinite loop so the clock keeps toggling
out on PA8 indefinitely for the logic analyzer to capture.

## Why this exercise mattered

This was the first time verifying chip behavior with an external instrument
rather than just trusting that the register writes "should" work — actually
seeing a clean, steady HSI waveform on PA8 on the logic analyzer confirmed the
RCC mux, the GPIO alternate-function wiring, and the AF-number lookup were all
correct.

It also became the natural entry point into learning **SWO (Serial Wire
Output) and ITM (Instrumentation Trace Macrocell)**: once a debug probe is
attached and can observe signals coming off the chip, the next question is
how that same kind of path lets you get `printf`-style debug output off a
board that has no screen at all. That's a separate signal (SWO, alongside
SWDIO/SWCLK) and a different mechanism (ITM stimulus ports packetizing data
and shifting it out bit by bit), but it's conceptually the same idea as this
exercise: the chip doesn't "display" anything itself, it just pushes signals
out a pin for an external device to pick up and interpret.

## Note

One thing worth being precise about: SWD (used for normal debugging in
STM32CubeIDE) uses separate physical pins (PA13/PA14) from PA8, so debugging
and this clock-output capture don't electrically conflict — the only
practical caveat is making sure the program is actually *running* (resumed
past any breakpoint, not halted) while capturing, since a halted core won't
necessarily keep toggling the output.
