;=====================================================
;  Autor:            Your Name
;  Erstellungsdatum: 07.05.2021
;  Beschreibung:     Port 5 Interrupt Service Routine & Vector Table Mapping
;  Datei:            port.asm
;=====================================================
            .cdecls C,LIST,"msp430.h"

            .global PORT5_ISR
            .global INIT_PORT1

            .text
            ; Force the ISR into the lower 16-bit address space region (< 0xFF80)
            ; This satisfies the 16-bit constraint of the MSP430 Interrupt Vector Table (IVT)
            .sect ".text:_isr"

PORT5_ISR:  mov.w  &P5IV, R12         ; Safe peripheral lookup into CPU register
            add.w  R12, PC            ; Add offset to branch down the jump table
            jmp    default_HND        ; 0x00 -> No interrupt pending
            jmp    default_HND        ; 0x02 -> P5.0
            jmp    default_HND        ; 0x04 -> P5.1
            jmp    default_HND        ; 0x06 -> P5.2
            jmp    default_HND        ; 0x08 -> P5.3
            jmp    default_HND        ; 0x0A -> P5.4
            jmp    P5_5_HND           ; 0x0C -> P5.5 (Switch S1 handling)
            jmp    P5_6_HND           ; 0x0E -> P5.6 (Switch S2 handling)
            jmp    default_HND        ; 0x10 -> P5.7

P5_5_HND:   bic.b  #BIT0, &P1OUT      ; Turn off LED1
            reti                      ; Return from interrupt (to rsetore CPU registers)

P5_6_HND:   bis.b  #BIT0, &P1OUT      ; Turn on LED1
            reti                      ; Return from interrupt 

default_HND: reti

; Map our custom ISR directly into the hardware Port 5 Vector allocation array
    .sect PORT5_VECTOR
    .short PORT5_ISR

    .text
INIT_PORT1: mov.b  #0xFF, &P1DIR      ; Configure all Port 1 pins as digital outputs
            mov.b  #0, &P1OUT         ; Initialize outputs to LOW
            reta                      ; Return from function call (return from subroutine)
            .end