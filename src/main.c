#include <stdint.h>

// ═════════════════════════════════════════
// REGISTER ADDRESSES
// ═════════════════════════════════════════

// RCC (Clock control)
#define RCC_AHB1ENR     (*(volatile uint32_t *)0x40023830)

// GPIOA (for LED on PA5)
#define GPIOA_MODER     (*(volatile uint32_t *)0x40020000)
#define GPIOA_BSRR      (*(volatile uint32_t *)0x40020018)

// GPIOC (for Button on PC13)
#define GPIOC_IDR       (*(volatile uint32_t *)0x40020810)

// ═════════════════════════════════════════
// HELPFUL MACROS
// ═════════════════════════════════════════

#define LED_ON()          (GPIOA_BSRR = (1 << 5))
#define LED_OFF()         (GPIOA_BSRR = (1 << 21))
#define BUTTON_PRESSED()  ((GPIOC_IDR & (1 << 13)) == 0)

// ═════════════════════════════════════════
// FUNCTIONS
// ═════════════════════════════════════════

void system_init(void) {
    // Step 1: Enable clock for GPIOA (LED) and GPIOC (Button)
    RCC_AHB1ENR |= (1 << 0);   // GPIOA clock
    RCC_AHB1ENR |= (1 << 2);   // GPIOC clock
    
    // Step 2: Configure PA5 as Output
    // PA5 uses bits 11:10 in MODER
    // Mode 01 = Output
    GPIOA_MODER &= ~(3 << 10);   // Clear both bits
    GPIOA_MODER |=  (1 << 10);   // Set bit 10 (mode = 01)
    
    // PC13 is already input by default
}

// ═════════════════════════════════════════
// MAIN PROGRAM
// ═════════════════════════════════════════

int main(void) {
    system_init();
    
    while (1) {
        if (BUTTON_PRESSED()) {
            LED_ON();
        } else {
            LED_OFF();
        }
    }
}
