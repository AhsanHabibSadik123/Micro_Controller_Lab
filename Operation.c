#define     RCC_BASE       0x40021000
#define     GPIOC_BASE     0x40011000

#define     RCC_APB2ENR    (*(volatile unsigned int*)(RCC_BASE+0x18))
#define     GPIOC_CRH      (*(volatile unsigned int*)(GPIOC_BASE+0x04))
#define     GPIOC_BSRR     (*(volatile unsigned int*)(GPIOC_BASE+0x10))
#define     GPIOC_BRR      (*(volatile unsigned int*)(GPIOC_BASE+0x14))      

void delay(){
    volatile unsigned int t = 3000000;
    while(t--);
}

int main(void){
    RCC_APB2ENR |= (1 << 4);

    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x2 << 20);

    unsigned int apsr;
    int a, b;
    while(1){
        
        // RESET THE xPSR REGISTER
        __asm volatile(
            "MOV R0, #0          \n"
            "MSR APSR_nzcvq, R0  \n"
            :
            :
            : "cc"
        );

        // ADD
        a = 10, b = 5;
        __asm volatile(
            "MOV R0, %1       \n"
            "MOV R1, %2       \n"
            "ADDS R2, R0, R1  \n"
            "MRS 0%, APSR     \n"
            : "=r"(apsr)     // output
            : "r"(a), "r"(b)  // input
            : "cc"
        );

        delay();

        
        // RESET the xPSR register
        __asm volatile(
            "MOV R0, #0           \n"
            "MSR APSR_nzcvq, R0   \n"
            :
            :
            : "cc"
        );

        // SUBS OPERATION FOR SUBTRACTION

        a = 10, b = 5;
        asm volatile(
            "MOV R0, %1         \n"
            "MOV R1, %2         \n"
            "SUBS R2, R0, R1    \n"
            "MRS %0, APSR       \n"
            : "=r"(apsr)
            : "r"(a), "r"(b)
            : "cc"
        );

    }
}