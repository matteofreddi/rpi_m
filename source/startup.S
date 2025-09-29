.global _start
_start:
    // disabilita interrupt
    mrs r0, cpsr
    orr r0, r0, #0xC0
    msr cpsr_c, r0

    // chiama main()
    bl main

hang: 
    b hang
