// Для кожного піна друкуємо те, що digitalWrite() бере
// з таблиць у Flash. Використовуємо ті самі макроси, що
// в ядрі Arduino.
//
//   порт   - код порту: 2 = B, 3 = C, 4 = D
//            (0 = такого піна немає)
//   маска  - який біт порту відповідає піну
//   таймер - код ШІМ-таймера (0 = ШІМ немає)
//   PORTx / PINx / DDRx - адреси регістрів цього порту


void setup() {
    Serial.begin(115200);

    // NUM_DIGITAL_PINS - кількість цифрових пінів (20):
    // D0-D13 і A0-A5, які мають номери 14-19.
    for (uint8_t pin = 0; pin < NUM_DIGITAL_PINS; pin++) {
        // Три пошуки в таблицях Flash (pgm_read_byte).
        uint8_t timer = digitalPinToTimer(pin);
        uint8_t mask = digitalPinToBitMask(pin);
        uint8_t port = digitalPinToPort(pin);

        // Адреси регістрів порту (pgm_read_word).
        volatile uint8_t* out = portOutputRegister(port);
        volatile uint8_t* in = portInputRegister(port);
        volatile uint8_t* mode = portModeRegister(port);

        Serial.print(F("пін "));
        Serial.print(pin);
        Serial.print(F(": порт="));
        Serial.print(port);
        Serial.print(F(" маска=0x"));
        Serial.print(mask, HEX);
        Serial.print(F(" таймер="));
        Serial.print(timer);
        Serial.print(F(" PORTx=0x"));
        Serial.print((uint16_t)out, HEX);
        Serial.print(F(" PINx=0x"));
        Serial.print((uint16_t)in, HEX);
        Serial.print(F(" DDRx=0x"));
        Serial.println((uint16_t)mode, HEX);
    }
}

void loop() {}
