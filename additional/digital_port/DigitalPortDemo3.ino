// Скетч показує регістри порту B, поки ви перемикаєте
// режим піна 8 з монітора порту.
//
// Клавіші:
//   i  pinMode(8, INPUT)
//   p  pinMode(8, INPUT_PULLUP)
//   l  pinMode(8, OUTPUT) + digitalWrite(8, LOW)
//   h  pinMode(8, OUTPUT) + digitalWrite(8, HIGH)
//   w  pinMode(8, INPUT) + digitalWrite(8, HIGH)
//
// Рекомендована послідовність: p, l, h, i, w, i.

const uint8_t kPin = 8;   // піну 8 відповідає біт 0 порту B

// Друкує байт двійковим кодом, зліва старший біт 7,
// справа молодший біт 0. Крайня права цифра - це D8.
void printBin(uint8_t v) {
    for (int8_t i = 7; i >= 0; i--) {
        Serial.print((v >> i) & 1);
    }
}

// Один рядок виводу:
//   DDRB  - напрям: 0 вхід, 1 вихід
//   PORTB - рівень (для виходу) або підтяжка (для входу)
//   PINB  - справжній рівень на ніжці
//   digitalRead(8) - те саме, що біт 0 у PINB
void dump(const __FlashStringHelper* what) {
    Serial.print(what);
    Serial.print(F(": DDRB="));
    printBin(DDRB);
    Serial.print(F("  PORTB="));
    printBin(PORTB);
    Serial.print(F("  PINB="));
    printBin(PINB);
    Serial.print(F("  digitalRead(8)="));
    Serial.println(digitalRead(kPin));
}

void setup() {
    Serial.begin(115200);
    Serial.println(F("i=INPUT  p=INPUT_PULLUP"));
    Serial.println(F("l=OUTPUT LOW  h=OUTPUT HIGH"));
    Serial.println(F("w=INPUT + digitalWrite(HIGH)"));

    // Початковий стан друкуємо один раз.
    pinMode(kPin, INPUT);
    dump(F("старт"));
}

void loop() {
    // Чекаємо клавішу. Рядок виводу з'являється лише
    // після натискання, тож флуду немає.
    if (!Serial.available()) {
        return;
    }

    switch (Serial.read()) {
        case 'i':
        // INPUT: DDR=0 і PORT=0 (підтяжки немає).
        pinMode(kPin, INPUT);
        dump(F("i INPUT"));
        break;
        case 'p':
        // INPUT_PULLUP: DDR=0, PORT=1 (підтяжка).
        pinMode(kPin, INPUT_PULLUP);
        dump(F("p INPUT_PULLUP"));
        break;
        case 'l':
        // Вихід, низький рівень: DDR=1, PORT=0.
        pinMode(kPin, OUTPUT);
        digitalWrite(kPin, LOW);
        dump(F("l OUTPUT, LOW"));
        break;
        case 'h':
        // Вихід, високий рівень: DDR=1, PORT=1.
        pinMode(kPin, OUTPUT);
        digitalWrite(kPin, HIGH);
        dump(F("h OUTPUT, HIGH"));
        break;
        case 'w':
        // Несподіванка 1: digitalWrite(HIGH) на ВХОДІ.
        // DDR лишається 0, а біт PORT стає 1.
        // Це вмикає ту саму підтяжку, що й INPUT_PULLUP.
        pinMode(kPin, INPUT);
        digitalWrite(kPin, HIGH);
        dump(F("w INPUT, потім digitalWrite(HIGH)"));
        break;
        default:
        break;   // інші символи (\r, \n) ігноруємо
    }
}
