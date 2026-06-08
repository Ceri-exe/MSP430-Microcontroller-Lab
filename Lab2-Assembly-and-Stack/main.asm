;=====================================================
;  Autor:                Name
;  Erstellungsdatum:     dd.mm.yyyy
;  Beschreibung:         2. Labor zur Vorlesung Mikrocomputertechnik mit Praktikum
;  Datei:                main.asm - Adressierungsarten, Makros, Unterprogramme und Stack
;=====================================================

;
;-------------------------------------------------------------------------------
            .cdecls C,LIST,"msp430.h"       ; Include device header file
            
;-------------------------------------------------------------------------------
            .def    RESET                   ; Export program entry-point to
                                            ; make it known to linker.

;--------------------------C O N S T A N T S---------------------------------------

TIME		.set 60000

;---------------------------V A R I A B L E S--------------------------------------

			.global RAMFUNC
			.bss RAMFUNC, 50			; reserve space for RAMFUNC
var1		.word 0

;--------------------------   M A C R O    -----------------------------------------
DELAY		.macro time, Reg
				mov time, Reg
start?:			sub #1, Reg
				jnz start?
				nop
			.endm
;-----------------------------------------------------------------------------------

;-------------------------------------------------------------------------------
            .text                           ; Assemble into program memory.
            .retain                         ; Override ELF conditional linking
                                            ; and retain current section.
            .retainrefs                     ; And retain any sections that have
                                            ; references to current section.

;-------------------------------------------------------------------------------
RESET       mov.w   #WDTPW|WDTHOLD,&WDTCTL  ; Stop watchdog timer

			mov #3C00h,SP					;CODE 1

			mov.b #11111111B, &P1DIR		;All pins of port 1 -> outputs
			mov.b #0, &P1OUT				;All port1 outputs -> low

			mov.b #10011111B, &P5DIR		;Pin 6 port 5 and 6 is a input / all other pins are outputs
			mov.b #01100000B, &P5REN		;Enable internal resistor for pin 6
			mov.b #01100000B, &P5OUT		;Internal resistor on pin 6 is a pull-up
			mov.w   #0, PM5CTL0				;Initialise digital I/O-Ports


;			movx.a #StartLed1Flash, R4		;CODE 2
;Lup:		cmp &StopLed1Flash, R4			;CODE 3
;			jne Lup


;-------------------------------------------------------------------------------
; Main starts loop here
;-------------------------------------------------------------------------------
main:
				;mova #TestS1SetLED1, PC
										;CODE 4
;				calla #TestS1SetLED1
				calla #UP

;				bit.b #00100000B, P5IN ; CHECK IF S2 is clicked
;				jz LED2_ON
;				bit.b #01000000B, P5IN ; CHECK IF S1 is clicked
;				jz LED_ON
;LED2_OFF:		bic.b #00000010B, P1OUT	; TURN BOTH LED OFF
;LED_OFF:		bic.b #00000001B, P1OUT
;				jmp main					;CODE 5
;
;LED_ON:			bis.b #00000001B, P1OUT
;				jmp main
;LED2_ON: 		bis.b #00000010B, P1OUT
				jmp main

											;CODE 6
StartLed1Flash:		DELAY #TIME, R9			;CODE 7
					xor.b #1, &P1OUT			;CODE 8
					DELAY #TIME, R8
					xor.b #10, &P1OUT
					jmp StartLed1Flash
StopLed1Flash:		mov R6, R6				;CODE 9



											;CODE 10
;AUFGABE 2

TestS1SetLED1:		bit.b #01000000B, P5IN
					jz LED_ON				;Springe zu on da sechstes BIT gesetzt ist
					bit.b #00100000B, P5IN
					jz LED2_ON				;Springe zu on da sechstes BIT gesetzt ist
					jmp LED_OFF
LED_ON:				bis.b #00000001B, P1OUT	;SETZE erstes BIT in P1OUT
					jmp TestS1SetLED1
LED2_ON: 		    bis.b #00000010B, P1OUT
					jmp TestS1SetLED1
LED_OFF:			bic.b #00000011B, P1OUT	;CLEAR erstes BIT in P1OUT
 					ret
;AUFGABE 2.3 3BFC es werden 4 vom alten Wert 3C00 abgezogen( um 2 bei calla und um 2 bei reta)
;Die werte der adressen werden in die Speicherzellen gelegt
;AUFGABE 2.4 0x40h 0x32h -> 00004032h Ruecksprungadresse von main
;AUFGABE 2.5 3C00h

UP:				add #1, var1
				jmp main
				nop
;AUFGABE 2.6 es wird immer eine neue adresse auf den stack gelegt
;-> d.h. der stack laeuft irgendwan ueber in den Variablen bereich Seite 165 im Skript

            
;-------------------------------------------------------------------------------
; Interrupt Vectors
;-------------------------------------------------------------------------------
            .sect   ".reset"                ; MSP430 RESET Vector
            .short  RESET
            
