# Button-Controlled LED on STM32 NUCLEO-F446RE

Bare‑metal firmware that turns the onboard LED on when the button is pressed, and off when released – no HAL, just direct register manipulation.

## Hardware
- NUCLEO-F446RE (no external parts)
- Onboard LED on **PA5**
- Onboard blue button on **PC13**

## Behaviour
- **Button pressed** → LED ON
- **Button released** → LED OFF

## Key Concepts Practised
- GPIO input/output at register level
- RCC clock enabling
- Atomic pin control using **BSRR**
- Active LOW input logic (`BUTTON_PRESSED() == 0`)
- Polling loop

## Code Overview
The button is active LOW, so we check for `(GPIOC_IDR & (1 << 13)) == 0`.  
The LED is toggled using `GPIOA_BSRR`:
- `LED_ON()`  → `BSRR = (1 << 5)`  (set PA5)
- `LED_OFF()` → `BSRR = (1 << 21)` (clear PA5, because `clear = pin + 16`)

## Build & Flash (STM32CubeIDE)
1. Create a new STM32CubeIDE project for the NUCLEO-F446RE.
2. Replace `Core/Src/main.c` with the content from `src/main.c`.
3. Build the project (hammer icon) → 0 errors, 0 warnings.
4. Run (green play button) → download to board.

After flashing, press the blue button to see the LED react immediately.

## Wiring
See [`docs/wiring.md`](docs/wiring.md) – the board already has everything built in.

## License
This project is licensed under the MIT License – see [LICENSE](LICENSE).
