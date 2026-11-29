// Не займає SRAM взагалі
constexpr byte LED_PIN{13};

// Крок 2: розкоментуйте масив у SRAM
const int tRam[100] = {1, 2, 3};

// Крок 3: розкоментуйте масив у Flash
// const int tFlash[100] PROGMEM = {1, 2, 3};

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    // Індекс змінний, щоб компілятор
    // не міг викинути масиви
    byte i = millis() % 100;

    // Крок 2: розкоментуйте рядок
    // Serial.println(tRam[i]);

    // Крок 3: розкоментуйте рядок
    // Serial.println(pgm_read_word(&tFlash[i]));
}

void loop() {}