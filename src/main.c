#include <stdint.h>

#define RCC_AHB1ENR	(*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER	(*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR	(*(volatile uint32_t *)0x40020014)
#define GPIOA_BSRR	(*(volatile uint32_t *)0x40020018)

#define CPU_FREQ_HZ		16000000U
#define CYCLES_PER_MS		(CPU_FREQ_HZ / 1000U)
#define CYCLES_PER_LOOP		10U
#define LOOPS_PER_MS		(CYCLES_PER_MS / CYCLES_PER_LOOP)

void delay_ms(uint32_t milliseconds);
void Reset_Handler(void);

// Vectortabelle am Anfang des Flash-Speichers (Wert1 = Top of Stack, Wert2 = Adresse der Funktion Reset_Handler)
__attribute__((section(".isr_vector"))) const uint32_t vectorTable[2] = { 0x20018000, (uint32_t)(uintptr_t)&Reset_Handler };

void delay_ms(uint32_t milliseconds)
{
	volatile uint32_t counter = 0;
	uint32_t loops = milliseconds * LOOPS_PER_MS;

	while (counter < loops)
	{
		counter++;
	}
}

void Reset_Handler(void)
{
	// Takt für GPIOA einschalten
	RCC_AHB1ENR |= (1U << 0);

	//  RCC_AHB1ENR einlesen um der Peripherie Zeit zu geben bereits zu sein (Erratum ES0299, 2.2.7)
	(void)RCC_AHB1ENR;

	// PA5 als Aufgang konfigurieren (ohne Takt würde das nicht klappen)
	uint32_t pin = 5;
	GPIOA_MODER &= ~(3U << (pin * 2));
	GPIOA_MODER |= (1U << (pin * 2));

	uint32_t bsrr_value = ((1U << 21) | (1U << 5)); //Bit 21 (BR) und Bit 5 (BS)
	while(1)
	{

		// PA5 umschalten
		bsrr_value ^= (1U << 5); //BR unverändert HIGH, BS umschalten, wenn BS HIGH hat dies Prio
		GPIOA_BSRR = bsrr_value;
		
		delay_ms(500); // delay von 0,5 s
	}
}

