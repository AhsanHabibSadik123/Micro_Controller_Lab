#define    RCC_BASE       0x40021000
#define    GPIOC_BASE     0x40011000


#define    RCC_APB2ENR    (*(volatile unsigned int*)(RCC_BASE+0x18))
#define    GPIOC_CRH      (*(volatile unsigned int*)(GPIOC_BASE+0x04))
#define    GPIOC_BSRR     (*(volatile unsigned int*)(GPIOC_BASE+0x10))
#define    GPIOC_BRR      (*(volatile unsigned int*)(GPIOC_BASE+0x14))


int main(void){
    RCC_APB2ENR |= (1 << 4);
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x2 << 20);

    unsigned int apsr;
    int a, b;

    while(1){
        // Reset the xPSR register

        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "r0", "cc"
        );

        // ADD operation
        a = 10, b = 5;
        __asm volatile(
            "MOV R0, %1          \n"
            "MOV R1, %2          \n"
            "ADDS R2, R1, R0     \n"
            "MRS %0, APSR        \n"
            : "=r"(apsr)
            : "r"(a), "r"(b)
            : "r0", "r1", "r2", "cc"
        );

        // Reset the xPSR register

        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "r0", "cc"
        );

        // SUB operation
        a = 10, b = 5;
        __asm volatile(
            "MOV R0, %1          \n"
            "MOV R1, %2          \n"
            "SUBS R2, R1, R0     \n"
            "MRS %0, APSR        \n"
            : "=r"(apsr)
            : "r"(a), "r"(b)
            : "r0", "r1", "r2", "cc"
        );

        // Reset the xPSR register

        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "r0", "cc"
        );

        // OR operation
        a = 0xFF, b = 0x00;
        __asm volatile(
            "MOV R0, %1          \n"
            "MOV R1, %2          \n"
            "ORRS R2, R1, R0     \n"
            "MRS %0, APSR        \n"
            : "=r"(apsr)
            : "r"(a), "r"(b)
            : "r0", "r1", "r2", "cc"
        );

        // Reset the xPSR register

        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "r0", "cc"
        );

        // AND operation
        a = 10, b = 5;
        __asm volatile(
            "MOV R0, %1          \n"
            "MOV R1, %2          \n"
            "ANDS R2, R1, R0     \n"
            "MRS %0, APSR        \n"
            : "=r"(apsr)
            : "r"(a), "r"(b)
            : "r0", "r1", "r2", "cc"
        );

        // Reset the xPSR register

        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "r0", "cc"
        );

        // Ex-OR operation
        a = 0xF0, b = 0xF0;
        __asm volatile(
            "MOV R0, %1          \n"
            "MOV R1, %2          \n"
            "EORS R2, R1, R0     \n"
            "MRS %0, APSR        \n"
            : "=r"(apsr)
            : "r"(a), "r"(b)
            : "r0", "r1", "r2", "cc"
        );

        // Reset the xPSR register

        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "r0", "cc"
        );

        // USAT operation
        a = 10;
        __asm volatile(
            "MOV R0, %1          \n"
            "USAT R1, #8, R0     \n"
            "MRS %0, APSR        \n"
            : "=r"(apsr)
            : "r"(a)
            : "r0", "r1", "cc"
        );

        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "r0", "cc"
        );

        // SSAT operation
        a = 10;
        __asm volatile(
            "MOV R0, %1          \n"
            "SSAT R1, #8, R0     \n"
            "MRS %0, APSR        \n"
            : "=r"(apsr)
            : "r"(a)
            : "r0", "r1", "cc"
        );
    }
}