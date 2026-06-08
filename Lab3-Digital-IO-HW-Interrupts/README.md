### 3. Lab 03: Hardware Interrupts & Assembly Jump Tables (`main.c`, `port.asm`)

* **Objective:** Transition from polling-based I/O check routines to asynchronous hardware Interrupt Service Routines (ISRs) to optimize power consumption and system responsiveness.

* **Key Implementations:**
  * **Asymmetrical ISR Space Optimization:** Configured a specialized memory link directive (`.sect ".text:_isr"`) to force the assembly execution memory context underneath the `0xFF80` threshold limitation boundary, ensuring compatibility with the architecture's 16-bit Interrupt Vector Table (IVT).
  * **Low-Overhead Priority Jump Table:** Implemented an optimized lookup vector scheme using `P5IV`. This architectural component accesses incoming interrupt offsets directly via hardwired hardware channels, updating status records in $O(1)$ calculation times and automatically clearing flags without explicit manual clearing code.
  * **Context Switching Protection:** Managed appropriate return mechanics across runtime transitions, differentiating uniform context returns for saving active CPU registers from structural subroutine adjustments (For instance with `reta`).