#define RCC_BASE (0x40021000)
#define RCC_IOPENR_OFFSET (0x34)
#define RCC_IOPENR (*(volatile unsigned int*)(RCC_BASE + RCC_IOPENR_OFFSET))

#define GPIOA (0x50000000)

#define GPIOA_MODER_OFFSET (0x00)
#define GPIOA_MODER (*(volatile unsigned int*)(GPIOA + GPIOA_MODER_OFFSET))

#define GPIOA_ODR_OFFSET (0x14)
#define GPIOA_ODR (*(volatile unsigned int*)(GPIOA + GPIOA_ODR_OFFSET))

void delay(unsigned int count) {
    while(count--) {
        asm volatile("nop");
    }
}
int main(void)
{
	RCC_IOPENR  |= (1 << 0);
	GPIOA_MODER &= ~(3 << 10);
	GPIOA_MODER |=  (1 << 10);
	GPIOA_ODR   |=  (1 << 5);

	while(1)
    {
        GPIOA_ODR |=  (1 << 5);
        delay(500000);

        GPIOA_ODR &= ~(1 << 5);
        delay(500000);
    }
}
