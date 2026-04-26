#define    RCC_BASE       0x40021000
#define    GPIOC_BASE     0x40011000

#define    RCC_APB2ENR    (*(volatile unsigned int*)(RCC_BASE+0x18))
#define    GPIOC_CRH      (*(volatile unsigned int*)(GPIOC_BASE+0x10))
#define    GPIOC_BSRR     (*(volatile unsigned int*)(GPIOC_BASE+0x04))
#define    GPIOC_BRR      (*(volatile unsigned int*)(GPIOC_BASE+0x14))

void delay(volatile unsigned int t){
    while(t--);
}

int main(void){
    RCC_APB2ENR |= (1 << 4);

    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (0x2 << 20);
    
    while(1){
        delay(300000);
        GPIOC_BRR = (1 << 13);
        delay(300000);
        GPIOC_BSRR = (1 << 13);
    }
}