# Lab 4: MSP430 Timer_A Architecture & Compare Modes

## Overview
Lab 4 of the **Microcomputer Technology** module during my Bachelor's studies. The lab focuses on utilizing the **Timer_A** module inside the TI MSP430 microcontroller to handle timing requirements precisely. 

The primary objective is to toggle an onboard LED (`P1.0`) at exact **0.5-second intervals** (producing a 1 Hz flashing square wave) using two completely distinct architectural methods:
1. **Interrupt-Driven Software Toggling** 
2. **Hardware Peripheral Output Toggling** (no CPU overhead)

---

## Hardware Configuration & Timing Calculations

### Clock Distribution Tree
* **Main Clock (MCLK):** 8 MHz (DCO)
* **Sub-main Clock (SMCLK):** 8 MHz (DCO)

### Timer Prescaler Math
To avoid overflow restrictions within the 16-bit Timer register ($2^{16} = 65,536$), the 8 MHz SMCLK clock source must be divided down. Timer_A uses a two-stage prescaler tree:
* **Stage 1 (Internal Divider `ID`):** Divided by 8
* **Stage 2 (Expansion Divider `TAIDEX`):** Divided by 8
$$\text{Total Clock Division} = 8 \times 8 = 64$$

$$\text{Timer Clock Frequency} = \frac{8\,\text{MHz}}{64} = 125\,\text{kHz}$$

### Target Match Value Calculation
To generate a precise time period ($\Delta t$) of **0.5 seconds**:
$$\text{Ticks} = \text{Timer Clock Frequency} \times \Delta t = 125\,\text{kHz} \times 0.5\,\text{s} = 62,500\,\text{ticks}$$

---

## Architectural Approaches

The firmware can be compiled to test two different architectural configurations by altering the `#define LAB_TASK` preprocessor directive in `main.c`.

### Method 1: Interrupt-Driven Software Blinking (`LAB_TASK 1`)
* **Operation:** The timer runs in **Continuous Mode** (counting sequentially from `0x0000` to `0xFFFF`). 
* **Mechanism:** When the timer count register matches the Capture/Compare register (`TA0CCR0`), it triggers a local hardware interrupt request. 
* **CPU Interaction:** The CPU pauses its current execution, branches to the ISR `Timer0_A0_ISR`, manually inverts the bit on `P1.0` via software (`P1OUT ^= BIT0`), and offsets the next trigger target by adding an additional 62,500 ticks (`TA0CCR0 += 62500`).

### Method 2: Hardware Peripheral Mode (`LAB_TASK 2`)
* **Operation:** The timer runs in **Up Mode** (counting from `0x0000` up to the value specified in `TA0CCR0` ($62500 - 1$), then automatically resetting back to zero).
* **Mechanism:** Port 1 Pin 0 (`P1.0`) is structurally remapped away from standard digital I/O function over to the internal timer hardware peripheral (`TA0.1`) using the configuration registers `P1SEL0` and `P1SEL1`.
* **CPU Interaction:** **Zero.** The Capture/Compare control register is set to Output Mode 4 (`OUTMOD_4` - Toggle). Every time the internal timer rolls over, the peripheral hardware physically toggles the state of the pin directly on the silicon level. The CPU remains completely unburdened and can either be shut down into a Low-Power Mode (LPM) or execute separate background logic.

---

## Secondary Features: Switch Polling
Parallel to the timer operation, the `while(1)` background loop continually polls physical switch **S1** mounted to pin `P5.6`. This is from a previous introductory task.
* The pin is structured with an internal **pull-up resistor**.
* Pushing the button pulls the digital line to **GND (Active Low)**.
* The software processes this input and mirrors the signal state on **LED2 (`P1.1`)**.

## Key Learning Outcomes
* Configured nested clock system structures (`CSCTL` registers) to match software definitions with target silicon physics.
* Mastered low-level bit manipulation of peripheral registers for MSP430 architecture.
* Realized the efficiency gap between interrupt handling and pure hardware peripheral autonomics (PWM/Compare output scaling).