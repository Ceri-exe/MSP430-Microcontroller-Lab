/* ===================================================== 
   Autor:                 Celil Sari 
   Erstellungsdatum:      12.07.2021 
   Beschreibung:          5. Labor zur Vorlesung Mikrocomputertechnik mit Praktikum
                          Analog-to-Digital Converter (ADC) und Pulsweitenmodulation (PWM)
 ===================================================== 
 */

#include <msp430.h> 
#include <stdint.h>

// Global volatile variables to hold raw digital values from analog readings
volatile uint16_t AD1 = 0;
volatile uint16_t AD2 = 0;

// ============================================================================
// ADC12 Interrupt Service Routine
// ============================================================================
#pragma vector = ADC12_B_VECTOR
__interrupt void ADwandlerISR(void) {
    // The ISR triggers when a sequence of channels completes conversion.
    // Reading the memory registers fetches the updated digital values.
    AD1 = ADC12MEM0;  // Holds digital value of Analog Input(0 - 255)
    AD2 = ADC12MEM1;  
}

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;           // Stop Watchdog Timer

    // --- GPIO Port Configuration ---
    P1OUT = 0x00;                       // Initial state Low
    P1DIR = 0xFF;                       // Set Port 1 as digital outputs (LEDs/PWM Outputs)

    // Remap Port 1 pins using secondary function multiplexer:
    // P1.0 and P1.1 -> Configured as Timer_A0 PWM Outputs (TA0.1 and TA0.2)
    // P1.2 and P1.3 -> Configured as ADC Analog Inputs (A2 and A3)
    P1SEL1 = BIT3 + BIT2;
    P1SEL0 = BIT3 + BIT2 + BIT1 + BIT0;

    PM5CTL0 &= ~LOCKLPM5;               // Disable default high-impedance mode

    // --- ADC12_B Configuration ---
    // Clock Source: SMCLK, Sequence Mode (sample multiple channels once), Triggered by Timer_A1
    ADC12CTL1 = ADC12SSEL_3 + ADC12CONSEQ_1 + ADC12SHS_4 + ADC12SHP_1;
    
    // 8-Bit conversion resolution (Output range: 0 to 255)
    ADC12CTL2 = ADC12RES__8BIT;
    
    // Sequence starts writing hardware conversions into memory buffer 0
    ADC12CTL3 = ADC12CSTARTADD__ADC12MEM0; 

    // Channel Memory Allocation Configuration
    ADC12MCTL0 = ADC12DIF_0 + ADC12VRSEL_0 + ADC12INCH_2; // Buffer 0: Single-ended, Vcc/Vss Ref, Channel A2
    ADC12MCTL1 = ADC12DIF_0 + ADC12VRSEL_0 + ADC12INCH_3 + ADC12EOS_1; // Buffer 1: Channel A3, End of Sequence

    ADC12IER0 = ADC12IE1;               // Enable interrupt for Buffer 1 (it triggers when whole sequence finishes)

    // Turn ADC ON and Enable Conversions
    ADC12CTL0 = ADC12SHT0_1 + ADC12MSC_1 + ADC12ON_1 + ADC12ENC_1;

    // --- Timer_A0 Configuration (PWM Generation) ---
    // Frequency: SMCLK / 1. Mode: Up-Mode (counts up to TA0CCR0 then resets)
    TA0CTL |= TASSEL__SMCLK + TACLR + MC__UP + ID__1;
    TA0EX0 = TAIDEX_0;
    
    TA0CCR0 = 255 - 1;                  // Set PWM period to 255 ticks (matches 8-bit ADC resolution)
    TA0CCR1 = 0;                        // Initial Duty Cycle for P1.0 = 0%
    TA0CCR2 = 0;                        // Initial Duty Cycle for P1.1 = 0%

    // Configure Capture/Compare blocks to Output Mode 7 (Reset/Set - Hardware PWM)
    TA0CCTL1 = CAP__COMPARE + OUTMOD_7 + CCIE_0;
    TA0CCTL2 = CAP__COMPARE + OUTMOD_7 + CCIE_0;

    // --- Timer_A1 Configuration (ADC Sample Trigger) ---
    // Runs independently to trigger an ADC hardware sweep exactly every 1 millisecond
    TA1CTL |= TASSEL__SMCLK + TACLR + MC__UP + ID__1;
    TA1CCTL1 = OUTMOD_3 + CAP__COMPARE + CCIE_0; // Set/Reset mode to produce hardware trigger pulses
    TA1CCR0 = 999;                      // Controls sample period
    TA1CCR1 = 998;                      // Creates brief pulse edge to trigger conversion

    __enable_interrupt();               // Enable Global Interrupts

    // --- Main Loop ---
    while(1) { 
        // Atomic transfer of ADC values to PWM duty cycle registers
        __disable_interrupt();
        TA0CCR1 = AD1;                  // Update PWM Duty Cycle for LED1
        TA0CCR2 = AD2;                  // Update PWM Duty Cycle for LED2
        __enable_interrupt();
    } 
}