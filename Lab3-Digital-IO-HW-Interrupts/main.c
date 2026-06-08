//=====================================================
//  Autor:            Celil Sari
//  Erstellungsdatum: 07.05.2021
//  Beschreibung:     Lab 3 - Digital I/O and Hardware Interrupts via Assembly Vector Tables
//  Datei:            main.c
//=====================================================

#include <msp430.h>

// External assembly function declarations
extern void INIT_PORT1(void);

void DoSomething(void){
    // Delays the CPU to simulate standard workload cycles
    __delay_cycles(250000UL);
}

void sysInit(void) {
    CSCTL0 = CSKEY;                     // Unlock Clock System registers
    CSCTL1 = DCORSEL + DCOFSEL_3;       // Configure DCO to run at 8 MHz
    CSCTL3 = DIVM__32 + DIVS_0;         // Set MCLK = 250 kHz (8MHz/32), SMCLK = 8 MHz
    CSCTL0_H = 0;                       // Lock Clock System registers
}

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;           // Stop watchdog timer

    sysInit();                          // Initialize system clocks
    INIT_PORT1();                       // Initialize Port 1 via external Assembly module

    // Configure Port 5 for Switches S1 (P5.5) and S2 (P5.6)
    P5DIR &= ~(BIT5 + BIT6);            // Set P5.5 and P5.6 as inputs
    P5REN |= (BIT5 + BIT6);             // Enable internal resistors
    P5OUT |= (BIT5 + BIT6);             // Configure internal resistors as Pull-Ups

    // Configure Interrupts on Port 5 (High-> Low transition)
    P5IES |= (BIT5 + BIT6);             // Select falling edge trigger
    P5IE  |= (BIT5 + BIT6);             // Enable Port 5 interrupts local mask

    PM5CTL0 &= ~LOCKLPM5;               // Core digital I/O high-impedance release
    P5IFG = 0;                          // Clear any residual pending interrupt flags

    __enable_interrupt();               // Enable global interrupts (Sets GIE bit in Status Register)

    while(1){
        DoSomething();                  // Main background thread activity loop
    }
}