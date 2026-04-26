#define    RCC_BASE       0x40021000
#define    GPIOC_BASE     0x40011000


#define    RCC_APB2ENR    (*(volatile unsigned int*)(RCC_BASE+0x18))
#define    GPIOC_CRH      (*(volatile unsigned int*)(GPIOC_BASE+0x04))
#define    GPIOC_BSRR     (*(volatile unsigned int*)(GPIOC_BASE+0x10))
#define    GPIOC_BRR      (*(volatile unsigned int*)(GPIOC_BASE+0x14))

void delay(){
	volatile unsigned int t = 3000;
	while(t--);
}

int main(void){
	RCC_APB2ENR |= (1 << 4);

	GPIOC_CRH &= ~(0xF << 20);
	GPIOC_CRH |= (0x2 << 20);

	unsigned int apsr;
	int a, b;

	while(1){
		// Clear all the flag bits
		__asm volatile(
			"MOV R1, #0           \n"
			"MSR apsr_nzcvq, R1   \n"
			:
			:
			: "cc"
		);

		// check negative bit (ADDS)
		a = 7 , b = -8;
		__asm volatile(
			"MOV R0, %1       \n"
			"MOV R1, %2       \n"
			"ADDS R2, R0, R1  \n"
			"MRS %0, APSR     \n"
			: "=r"(apsr)
			: "r"(a), "r"(b)
			: "cc"
		);
		if(apsr & (1 << 31)){
			GPIOC_BRR = (1 << 13);
		}else{
			GPIOC_BSRR = (1 << 13);
		}

		__asm volatile(
					"MOV R1, #0           \n"
					"MSR apsr_nzcvq, R1   \n"
					:
					:
					: "cc"
				);

		// check zero bit
		a = 6, b = 	6;
		__asm volatile(
			"MOV R0, %1        \n"
			"MOV R1, %2        \n"
			"SUBS R2, R0, R1   \n"
			"MRS %0, APSR      \n"
			: "=r"(apsr)
			:"r"(a), "r"(b)
			: "cc"
		);
		if(apsr & (1 << 30)){
			GPIOC_BRR = (1 << 13);
		}else{
			GPIOC_BSRR = (1 << 13);
		}

				/* ============================================================
		Multiplication and Division with xPSR Observation
		STM32F103C8T6 (ARM Cortex-M3)
		============================================================ */

		unsigned int apsr;
		int a, b, result;

		/* ================= MULTIPLICATION ================= */
		/* MUL does NOT update flags automatically.
		Therefore, use CMP afterward to update APSR. */

		a = 25;
		b = -4;

		__asm volatile(
			"MOV R0, %2        \n"
			"MOV R1, %3        \n"
			"MUL R2, R0, R1    \n"   // R2 = a * b
			"MOV %1, R2        \n"   // Store result
			"CMP R2, #0        \n"   // Update N and Z flags
			"MRS %0, APSR      \n"   // Read APSR
			: "=r"(apsr), "=r"(result)
			: "r"(a), "r"(b)
			: "r0", "r1", "r2", "cc"
		);

		/* Check flags */
		if (apsr & (1U << 31)) {
			/* Negative result */
			GPIOC_BRR = (1 << 13);
		} else {
			GPIOC_BSRR = (1 << 13);
		}

		/* ============================================================
		DIVISION
		UDIV/SDIV also do NOT update flags automatically.
		Use CMP after division.
		============================================================ */

		a = -100;
		b = 4;

		__asm volatile(
			"MOV R0, %2        \n"
			"MOV R1, %3        \n"
			"SDIV R2, R0, R1   \n"   // Signed division
			"MOV %1, R2        \n"
			"CMP R2, #0        \n"   // Update N and Z
			"MRS %0, APSR      \n"
			: "=r"(apsr), "=r"(result)
			: "r"(a), "r"(b)
			: "r0", "r1", "r2", "cc"
		);

		/* Check negative flag */
		if (apsr & (1U << 31)) {
			GPIOC_BRR = (1 << 13);
		} else {
			GPIOC_BSRR = (1 << 13);
		}

	    //Logical AND
		__asm volatile(
					"MOV R1, #0           \n"
					"MSR apsr_nzcvq, R1   \n"
					:
					:
					: "cc"
				);

		a = 1, b = 1;
		__asm volatile(
			"MOV R0, %1       \n"
			"MOV R1, %2       \n"
			"ANDS R2, R0, R1  \n"
			"MRS %0, APSR     \n"
			: "=r"(apsr)
			: "r"(a), "r"(b)
			: "cc"
		);
		if(apsr & (1 << 30)){
			GPIOC_BRR = (1 << 13);
		}else{
			GPIOC_BSRR = (1 << 13);
		}

		//OR operation
        __asm volatile(
					"MOV R1, #0           \n"
					"MSR apsr_nzcvq, R1   \n"
					:
					:
					: "cc"
				);

		a = 0, b = 0;
		__asm volatile(
			"MOV R0, %1       \n"
			"MOV R1, %2       \n"
			"ORRS R2, R0, R1  \n"
			"MRS %0, APSR     \n"
			: "=r"(apsr)
			: "r"(a), "r"(b)
			: "cc"
		);
		if(apsr & (1 << 30)){
			GPIOC_BRR = (1 << 13);
		}else{
			GPIOC_BSRR = (1 << 13);
		}

		// EORS (Ex-OR) operation

		a = 0xFF, b = 0xFF;
         __asm volatile(
					"MOV R1, #0           \n"
					"MSR apsr_nzcvq, R1   \n"
					:
					:
					: "cc"
				);
		__asm volatile(
			"MOV R0, %1       \n"
			"MOV R1, %2       \n"
			"EORS R2, R0, R1  \n"
			"MRS %0, APSR     \n"
			: "=r"(apsr)
			: "r"(a), "r"(b)
			: "cc"
		);

		__asm volatile(
			"MOV R0, #0          \n"
			"MSR apsr_nzcvq, R0   \n"
			:
			:
			: "cc"
		);

		a = 200;

		__asm volatile(
			"MOV R0, %1       \n"
			"SSAT R1, #8, R0  \n"
			"MRS %0, APSR     \n"
			: "=r"(apsr)
			: "r"(a)
			: "cc"
		);
	}
}