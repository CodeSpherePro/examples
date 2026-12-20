// M3. Картинка з масиву байтів
//
// Картинка на матриці 8x8 це 8 байтів: по байту на рядок. Кожен
// біт байта це один піксель: 1 світиться, 0 ні. Старший біт (7)
// це лівий стовпець, молодший (0) правий.
//
// Скетч сканує рядки з паузою 1 мс (кадр 8 мс, 125 кадрів/с), тож
// око бачить суцільну картинку. Монітор порту малює ту саму
// картинку текстом, щоб було видно, як байти стають пікселями.
//
// Клавіші монітора порту (115200 бод):
//   1  серце
//   2  смайлик
//   3  стрілка вправо
//
// Схема така сама, як у M1.

// ---- Підключення 1588BS (див. схему в M1) ----
// ROW_PIN: рядки 0..7 (піни матриці 9, 14, 8, 12, 1, 7, 2, 5).
// COL_PIN: стовпці A..H (піни матриці 13, 3, 4, 10, 6, 11, 15, 16).
// Якщо серце віддзеркалене чи перевернуте, змініть порядок номерів
// у ROW_PIN або COL_PIN.
const uint8_t ROW_PIN[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const uint8_t COL_PIN[8] = {10, 11, 12, 13, A0, A1, A2, A3};
const bool ROWS_ARE_ANODES = true;

const uint8_t ROW_ON  = ROWS_ARE_ANODES ? HIGH : LOW;
const uint8_t ROW_OFF = ROWS_ARE_ANODES ? LOW : HIGH;
const uint8_t COL_ON  = ROWS_ARE_ANODES ? LOW : HIGH;
const uint8_t COL_OFF = ROWS_ARE_ANODES ? HIGH : LOW;

// Три картинки. Кожен рядок масиву це один рядок матриці
// згори донизу.
const uint8_t IMAGES[3][8] = {
    {  // серце
        0b01100110,
        0b11111111,
        0b11111111,
        0b11111111,
        0b01111110,
        0b00111100,
        0b00011000,
        0b00000000
    },
    {  // смайлик
        0b00111100,
        0b01000010,
        0b10100101,
        0b10000001,
        0b10100101,
        0b10011001,
        0b01000010,
        0b00111100
    },
    {  // стрілка вправо
        0b00001000,
        0b00001100,
        0b00001110,
        0b11111111,
        0b11111111,
        0b00001110,
        0b00001100,
        0b00001000
    }
};

uint8_t chosen = 0;        // яка картинка зараз на матриці
uint8_t scanRow = 0;       // який рядок показати наступним
uint32_t lastScan = 0;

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

// Малює картинку текстом: # світиться, . не світиться, поруч
// двійковий код байта цього рядка.
void printImage(uint8_t n) {
    for (uint8_t r = 0; r < 8; r++) {
        uint8_t bits = IMAGES[n][r];
        for (int8_t b = 7; b >= 0; b--) {
            Serial.print(((bits >> b) & 1) ? '#' : '.');
        }
        Serial.print(F("   "));
        for (int8_t b = 7; b >= 0; b--) {
            Serial.print((bits >> b) & 1);
        }
        Serial.println();
    }
    Serial.println();
}

void choose(uint8_t n) {
    chosen = n;
    if (n == 0) {
        Serial.println(F("серце"));
    } else if (n == 1) {
        Serial.println(F("смайлик"));
    } else {
        Serial.println(F("стрілка вправо"));
    }
    printImage(n);
}

void setup() {
    Serial.begin(115200);
    for (uint8_t i = 0; i < 8; i++) {
        pinMode(ROW_PIN[i], OUTPUT);
        pinMode(COL_PIN[i], OUTPUT);
        digitalWrite(ROW_PIN[i], ROW_OFF);
        digitalWrite(COL_PIN[i], COL_OFF);
    }
    Serial.println(F("M3. Картинка з масиву байтів. Клавіші 1, 2, 3."));
    choose(0);
}

void loop() {
    if (Serial.available()) {
        char k = Serial.read();
        if (k >= '1' && k <= '3') {
            choose(k - '1');
        }
    }

    // Сканування без delay(): раз на мілісекунду наступний рядок.
    if (millis() != lastScan) {
        lastScan = millis();
        showRow(scanRow, IMAGES[chosen][scanRow]);
        scanRow = (scanRow + 1) & 7;
    }
}
