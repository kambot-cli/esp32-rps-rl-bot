# ESP32 Rock Paper Scissors RL Bot (Prototype)

A proof-of-concept hardware game bot powered by an ESP32 that plays Rock Paper Scissors using physical pushbuttons and a 16x2 I2C LCD display. Instead of picking moves randomly, the bot uses Reinforcement Learning to track player habits and adapt its strategy over multiple rounds.

## How It Works
1. **Player Input:** Three tactile pushbuttons on a breadboard let the player choose Rock, Paper, or Scissors.
2. **Adaptive Prediction:** The bot updates its internal decision weights after every round based on wins, losses, and player move patterns.
3. **Real-Time Feedback:** A 16x2 I2C LCD displays the current game state, bot choices, and round outcomes immediately.

## Hardware Used
* ESP32 Development Board
* 16x2 Character LCD Display (with I2C Backpack)
* 3x Tactile Pushbuttons (Rock, Paper, Scissors)
* Breadboard & Jumper Wires

## Build Notes & Process
* **Status:** Functional Breadboard Proof-of-Concept.
* **My Role:** Circuit design, pushbutton and I2C wiring, core game state logic, hardware debugging, and testing gameplay balance.
* **Tools Used:** AI was used as a development tool to assist with reinforcement learning weight tuning and bug hunting.

## Future Improvements (v2)
* Save learned player weights to the ESP32's non-volatile flash memory (NVS/Preferences) so the bot remembers playstyles after being unplugged.
* Solder the circuit onto a perfboard and build a handheld 3D-printed arcade enclosure.
* Add a buzzer for retro sound effects and LEDs for win/loss indicators.
