/* ===================================================== 
   Autor:                 Celil Sari 
   Erstellungsdatum:      12.06.2021 
   Beschreibung:          4. Labor zur Vorlesung Mikrocomputertechnik mit Praktikum
                          Timer A Module und Compare Modus der CC-Einheiten
 ===================================================== 
 */ 

#include <msp430.h>  
#include "Labor4.h" 

// Define which task to build: 
// 1 = Task 4.1 (Interrupt Driven Blinking)
// 2 = Task 4.2-4.5 (Hardware Peripheral Output Mode Blinking)
#define LAB_TASK 2

void sysInit(void) { 
    CSCTL0 = CSKEY;                     // Unlock CS-registers
    CSCTL1 = DCORSEL + DCOFSEL_3;       // Set DCO to 8 MHz 
    CSCTL3 = DIVM_0 + DIVS_0;           // MCLK = 8 MHz (DIV=1), SMCLK = 8 MHz (DIV=1)
    CSCTL0_H = 0;                       // Re-lock CS-registers 
} 

#if (LAB_TASK == 1)
// ============================================================================
// METHOD 1: INTERRUPT DRIVEN TIMER (Task 4.1)
// ============================================================================
#pragma vector = TIMER0_A0_VECTOR 
__interrupt void Timer0_A0_ISR(void) { 
    P1OUT ^= BIT0;                      // Toggle LED1 manually via CPU
    TA0CCR0 += 62500;                   // Offset next interrupt by 0.5s (Continuous mode)
} 
#endif

int main(void) 
{ 
    WDTCTL = WDTPW | WDTHOLD;           // Stop Watchdog Timer

    sysInit();                          // Initialize Clocks (MCLK = SMCLK = 8 MHz)

    // --- GPIO Initialization ---
    P1DIR = 0xFF;                       // Set all Port 1 pins as outputs 
    P1OUT = 0x00;                       // Clear Port 1 outputs

    P5DIR &= ~BIT6;                     // Set P5.6 (S1) as input 
    P5REN |= BIT6;                      // Enable pull-up/down resistor on P5.6
    P5OUT |= BIT6;                      // Configure pull-up resistor (Active Low Switch)
    
    PM5CTL0 &= ~LOCKLPM5;               // Disable the GPIO power-on default high-impedance mode

    // --- Timer_A0 Pre-scaler Configuration ---
    // Clock Source: SMCLK (8 MHz). Total Divider = 8 (ID) * 8 (TAIDEX) = 64.
    // Timer Clock Frequency = 8 MHz / 64 = 125 kHz.
    TA0CTL = ID__8;                     // Stage 1 Divider: /8
    TA0EX0 = TAIDEX__8;                 // Stage 2 Divider: /8

#if (LAB_TASK == 1)
    // --- Method 1 Setup ---
    TA0CCR0 = 62500;                    // 62500 counts at 125 kHz = 0.5 seconds
    TA0CCTL0 |= CCIE_1;                 // Enable local CCIE interrupt (fixed typo)
    TA0CTL |= TASSEL__SMCLK + TACLR + MC__CONTINUOUS; // Start Timer in Continuous Mode
    __enable_interrupt();               // Enable global interrupts 

#elif (LAB_TASK == 2)
    // --- Method 2 Setup (Hardware Peripheral PWM Mode) ---
    P1SEL1 &= ~BIT0;                    // Configure P1.0 multiplexer for TA0.1 peripheral output
    P1SEL0 |= BIT0;                     
    
    TA0CCTL1 = OUTMOD_4 + CAP__COMPARE; // Set Capture/Compare 1 to Toggle Mode
    TA0CCR1 = 0;                        // Duty cycle boundary/toggle point
    TA0CCR0 = 62500 - 1;                // Set Up-Mode period reset point (0.5 seconds)
    
    TA0CTL |= TASSEL__SMCLK + TACLR + MC__UP; // Start Timer in Up Mode
#endif

    // --- Main Application Loop ---
    while(1) { 
        // Polling Switch S1 (P5.6). If pressed (Low), turn on LED2 (P1.1)
        if ((P5IN & BIT6) == 0) {
            P1OUT |= BIT1; 
        } else {
            P1OUT &= ~BIT1; 
        }
    } 
}