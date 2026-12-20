// M2. Як працює динамічна індикація: сканування в уповільненні
//
// Матриця показує серце, але в кожен момент світиться лише ОДИН
// рядок. Ми по колу вмикаємо рядки 1..8. Коли пауза між рядками
// маленька (1 мс), око не встигає помітити перемикання і бачить
// цілу картинку. Збільшуйте паузу, і сканування стає видно.
//
// Клавіші монітора порту (115200 бод):
//   s  повільніше: пауза між рядками x2
//   f  швидше: пауза між рядками /2
//   0  пауза 150 мс (сканування видно оком)
//   1  пауза 1 мс (звичайний режим: суцільна картинка)
//   p  стоп/продовження: лишається горіти лише один рядок
//      (клавіші s f 0 1 теж продовжують сканування)
//
// Схема така сама, як у M1.

// ---- Підключення 1588BS (див. схему в M1) ----
// ROW_PIN: рядки 0..7 (піни матриці 9, 14, 8, 12, 1, 7, 2, 5).
// COL_PIN: стовпці A..H (піни матриці 13, 3, 4, 10, 6, 11, 15, 16).
// У моніторі рядки нумеруються 1..8: це місце в масиві картинки.
const uint8_t ROW_PIN[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const uint8_t COL_PIN[8] = {10, 11, 12, 13, A0, A1, A2, A3};
const bool ROWS_ARE_ANODES = true;

const uint8_t ROW_ON  = ROWS_ARE_ANODES ? HIGH : LOW;
const uint8_t ROW_OFF = ROWS_ARE_ANODES ? LOW : HIGH;
const uint8_t COL_ON  = ROWS_ARE_ANODES ? LOW : HIGH;
const uint8_t COL_OFF = ROWS_ARE_ANODES ? HIGH : LOW;

// Картинка: 8 байтів, по байту на рядок. Біт 1: піксель світиться.
// Старший біт (7) це лівий стовпець, молодший (0) правий.
const uint8_t IMAGE[8] = {
    0b01100110,
    0b11111111,
    0b11111111,
    0b11111111,
    0b01111110,
    0b00111100,
    0b00011000,
    0b00000000
};

uint16_t rowDelay = 150;   // пауза між рядками, мс
uint8_t current = 0;       // який рядок показати наступним
bool paused = false;
uint32_t lastStep = 0;

// Показує один рядок: попередній гасить, виставляє стовпці
// за бітами байта, вмикає цей рядок.
void showRow(uint8_t r, uint8_t bits) {
    static int8_t previous = -1;
    if (previous >= 0) {
        digitalWrite(ROW_PIN[previous], ROW_OFF);
    }
    for (uint8_t c = 0; c < 8; c++) {
        bool on = bits & (0x80 >> c);
        digitalWrite(COL_PIN[c], on ? COL_ON : COL_OFF);
    }
    digitalWrite(ROW_PIN[r], ROW_ON);
    previous = r;
}

// Друкує байт двійковим кодом: зліва біт 7, справа біт 0.
void printBin(uint8_t v) {
    for (int8_t b = 7; b >= 0; b--) {
        Serial.print((v >> b) & 1);
    }
}

// Скільки триває один повний кадр і скільки це кадрів за секунду.
void printStatus() {
    uint32_t frameMs = 8UL * rowDelay;
    Serial.print(F("пауза між рядками: "));
    Serial.print(rowDelay);
    Serial.print(F(" мс; кадр (8 рядків): "));
    Serial.print(frameMs);
    Serial.print(F(" мс; "));
    Serial.print(1000.0 / frameMs, 2);
    Serial.println(F(" кадрів/с"));
}

void handleKey(char k) {
    if (k == 's' && rowDelay < 600) {
        rowDelay *= 2;
    } else if (k == 'f' && rowDelay > 1) {
        rowDelay /= 2;
    } else if (k == '0') {
        rowDelay = 150;
    } else if (k == '1') {
        rowDelay = 1;
    } else if (k == 'p') {
        paused = !paused;
        Serial.println(paused ? F("СТОП: світиться лише один рядок")
        : F("продовжуємо сканування"));
        return;
    } else {
        return;
    }
    paused = false;
    printStatus();
}

void setup() {
    Serial.begin(115200);
    for (uint8_t i = 0; i < 8; i++) {
        pinMode(ROW_PIN[i], OUTPUT);
        pinMode(COL_PIN[i], OUTPUT);
        digitalWrite(ROW_PIN[i], ROW_OFF);
        digitalWrite(COL_PIN[i], COL_OFF);
    }
    Serial.println(F("M2. Сканування рядків. Клавіші: s f 0 1 p"));
    printStatus();
}

void loop() {
    if (Serial.available()) {
        handleKey(Serial.read());
    }

    if (!paused && millis() - lastStep >= rowDelay) {
        lastStep = millis();
        showRow(current, IMAGE[current]);

        // Опис кожного кроку друкуємо лише коли паузи довгі: у
        // швидкому режимі друк затримав би сканування.

        if (rowDelay >= 50) {
            Serial.print(F("світиться тільки рядок "));
            Serial.print(current + 1);
            Serial.print(F(": "));
            printBin(IMAGE[current]);
            Serial.println();
        }
        current = (current + 1) % 8;
    }
}
