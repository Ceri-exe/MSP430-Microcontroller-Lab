# Lab 5: Hardware-Automated ADC Sampling and PWM Dimming Tree

## Overview
Lab 5 of the **Microcomputer Technology** module during my Bachelor's studies. The project demonstrates an , implementation of hardware-level automation inside the TI MSP430 microcontroller.

The application reads continuous voltages from two independent analog channels (`A2` and `A3`), translates them into digital arrays via the **Analog-to-Digital Converter ADC12**, and pipes the results directly into **Timer_A0** to control the duty cycle of two high-frequency Pulse-Width Modulation (PWM) signals outputted to LEDs (`P1.0` and `P1.1`). 

---

## Architecture

Rather than relying on resource-intensive CPU polling software loops, this system architecture is **entirely hardware-driven**:

1. **The Sampling Trigger (Timer_A1):** Timer_A1 is configured as an independent, free-running clock cycle. It produces a highly accurate hardware pulse exactly every 1 millisecond without involving the main processor execution.

2. **Autonomous Conversions (ADC12):** This pulse directly triggers the ADC peripheral via internal routing (`ADC12SHS_4`). The ADC wakes up, executes a sequence sweep across channel `A2` and `A3`, stores the data, and alerts the CPU when the complete payload is finalized.

3. **The Matching Hardware Pipeline (Timer_A0):** The ADC resolution is set to **8-bit mode**, limiting digital output steps to exactly $0 \rightarrow 255$. Correspondingly, the PWM timer period (`TA0CCR0`) is scaled to $255 - 1$. 

---

## Hardware Configuration Formulas

### PWM Generation (Timer_A0)
* **Clock Source:** SMCLK (8 MHz)
* **Prescalers:** 1x (`ID__1` and `TAIDEX_0`)
* **Target Resolution:** 8-bit ($2^8 = 256$ steps)

$$\text{PWM Signal Frequency} = \frac{\text{SMCLK Source}}{\text{TA0CCR0}} = \frac{8\,\text{MHz}}{256} = 31.25\,\text{kHz}$$
*Note: A PWM frequency of 31.25 kHz ensures high-speed, flicker-free dimming for physical components.*

### Automated Trigger Frequency (Timer_A1)
* **Target Sampling Delay:** 1 millisecond (1,000 Hz sample rate)
* **Match Target Math:**

$$\text{Ticks} = 8\,\text{MHz} \times 0.001\,\text{seconds} = 8,000\,\text{ticks}$$
To achieve 1 ms timing cleanly, an internal hardware selection adjusts the raw counter parameters safely below macro ceilings.

---