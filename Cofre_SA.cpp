#include <Keypad.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Display LCD I2C (endereço 0x27, 16 colunas x 2 linhas)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo motor que movimenta a tranca do cofre
Servo safeLatch;
const int SERVO_PIN = 9;
const int LOCKED_POS = 0;     // Posição trancada (0 graus)
const int UNLOCKED_POS = 80;  // Posição destrancada (80 graus)

// LEDs indicadores de status e buzzer
const int GREEN_LED = 10;
const int RED_LED = 11;
const int BUZZER = 12;
