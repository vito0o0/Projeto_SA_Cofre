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

// Configuração do teclado matricial 4x4
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Pinagem do teclado: linhas nos pinos D2-D5, colunas nos pinos D6, D7, D8 e A1
byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, A1};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

const String CORRECT_PIN = "1234"; // Senha correta padrão
String enteredPIN = "";            // Armazena a senha digitada até o momento
int wrongAttempts = 0;             // Contador de tentativas incorretas consecutivas

void setup() {
  // Inicializa o display LCD
  lcd.init();
  lcd.backlight();

  // Configura LEDs e buzzer como saída e inicia todos desligados
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

    // Inicia o sistema com o cofre trancado
  safeLatch.attach(SERVO_PIN);
  safeLatch.write(LOCKED_POS);

  showHomeScreen();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    // Emite um bipe curto a cada tecla pressionada
    tone(BUZZER, 1000, 50);

    // '#' = confirmar senha (Enter)
    if (key == '#') {
      checkPIN();
    }
    // '*' = limpar senha digitada
    else if (key == '*') {
      enteredPIN = "";
      showHomeScreen();
    }

   // Aceita apenas dígitos numéricos, com limite de até 4 caracteres
    else if (key >= '0' && key <= '9') {
      if (enteredPIN.length() < 4) {
        enteredPIN += key;
        // Exibe um asterisco (*) no LCD para cada dígito inserido
        lcd.setCursor(5 + enteredPIN.length() - 1, 1);
        lcd.print("*");
      }
    }
  }
}

// Desenha a tela inicial padrão no LCD
void showHomeScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" COFRE DIGITAL ");
  lcd.setCursor(0, 1);
  lcd.print("PIN: ");
}

// Verifica a senha digitada e executa a ação correspondente
void checkPIN() {
  // Senha correta: destranca o cofre
  if (enteredPIN == CORRECT_PIN) {
    wrongAttempts = 0;
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("COFRE DIGITAL");
    lcd.setCursor(0, 1);
    lcd.print("DESTRAVANDO...");

    // Som de confirmação (acesso liberado)
    tone(BUZZER, 1500, 150);
    delay(200);
    tone(BUZZER, 2000, 200);

    // Abre a tranca e mantém aberta por 4 segundos
    safeLatch.write(UNLOCKED_POS);
    delay(4000);

    // Tranca o cofre novamente
    safeLatch.write(LOCKED_POS);
    digitalWrite(GREEN_LED, LOW);
    enteredPIN = "";
    showHomeScreen();
  }

  // Senha incorreta
  else {
    wrongAttempts++;
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SENHA INCORRETA!");
    lcd.setCursor(0, 1);
    lcd.print("TENTE NOVAMENTE");

    // Tom grave de erro
    tone(BUZZER, 400, 500);
    delay(1500);
    digitalWrite(RED_LED, LOW);
    enteredPIN = "";

    // Após 3 tentativas erradas seguidas, dispara o alarme e bloqueia por 5 segundos
    if (wrongAttempts >= 3) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("ALARME!");
      lcd.setCursor(0, 1);
      lcd.print("AGUARDE 5 SEG");
      digitalWrite(RED_LED, HIGH);

    // Tons alternados de sirene (1 segundo por repetição, totalizando 5 segundos)
      for (int i = 0; i < 5; i++) {
        tone(BUZZER, 700, 400);
        delay(500);
        tone(BUZZER, 1200, 400);
        delay(500);
      }

      digitalWrite(RED_LED, LOW);
      wrongAttempts = 0;
    }

    showHomeScreen();
  }
}

