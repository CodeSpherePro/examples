// M1. Тест розпіновки і полярності матриці 8x8
//
// Що робить: по черзі засвічує кожен рядок цілком, потім кожен
// стовпець цілком, потім пробігає по всіх 64 пікселях. Так одразу
// видно переплутаний дріт: рядок має світитися цілою лінією,
// стовпець теж, піксель - однією цяткою.
//
// Схема для матриці 1588BS (вигляд спереду, напис унизу; піни 1-8
// знизу зліва направо, 16-9 зверху зліва направо):
//   рядки 0..7 (аноди, напряму на піни Arduino):
//     рядок 0 пін 9  -> D2     рядок 4 пін 1 -> D6
//     рядок 1 пін 14 -> D3     рядок 5 пін 7 -> D7
//     рядок 2 пін 8  -> D4     рядок 6 пін 2 -> D8
//     рядок 3 пін 12 -> D5     рядок 7 пін 5 -> D9
//   стовпці A..H (катоди, кожен через резистор 1 кОм):
//     A пін 13 -> D10    E пін 6  -> A0
//     B пін 3  -> D11    F пін 11 -> A1
//     C пін 4  -> D12    G пін 15 -> A2
//     D пін 10 -> D13    H пін 16 -> A3
// Який рядок фізично верхній, а який стовпець лівий, покаже цей
// тест. Якщо картинка буде віддзеркалена, змініть порядок номерів
// у ROW_PIN або COL_PIN.
//
// Нічого не світиться або світиться навпаки? Змініть
// ROWS_ARE_ANODES (true або false).
//
// Клавіша h: режим вимірювання струму (один рядок горить
// постійно), q: вихід з нього.
//
// Монітор порту: 115200 бод.

// ---- Підключення: змініть під свою схему ----
const uint8_t ROW_PIN[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const uint8_t COL_PIN[8] = {10, 11, 12, 13, A0, A1, A2, A3};

// true:  рядки підключені до анодів. Рядок вмикаємо HIGH,
//        стовпець вмикаємо LOW.
// false: навпаки.
const bool ROWS_ARE_ANODES = true;

const uint8_t ROW_ON  = ROWS_ARE_ANODES ? HIGH : LOW;
const uint8_t ROW_OFF = ROWS_ARE_ANODES ? LOW : HIGH;
const uint8_t COL_ON  = ROWS_ARE_ANODES ? LOW : HIGH;
const uint8_t COL_OFF = ROWS_ARE_ANODES ? HIGH : LOW;

// Усі лінії в стан "вимкнено": жоден світлодіод не світиться.
void allOff() {
    for (uint8_t i = 0; i < 8; i++) {
        digitalWrite(ROW_PIN[i], ROW_OFF);
        digitalWrite(COL_PIN[i], COL_OFF);
    }
}

// Один рядок цілком: усі 8 стовпців увімкнені.
void lightRow(uint8_t r) {
    allOff();
    for (uint8_t c = 0; c < 8; c++) {
        digitalWrite(COL_PIN[c], COL_ON);
    }
    digitalWrite(ROW_PIN[r], ROW_ON);
}

// Один стовпець цілком: усі 8 рядків увімкнені.
void lightCol(uint8_t c) {
    allOff();
    for (uint8_t r = 0; r < 8; r++) {
        digitalWrite(ROW_PIN[r], ROW_ON);
    }
    digitalWrite(COL_PIN[c], COL_ON);
}

// Один піксель: рядок і стовпець, що перетинаються.
void lightPixel(uint8_t r, uint8_t c) {
    allOff();
    digitalWrite(COL_PIN[c], COL_ON);
    digitalWrite(ROW_PIN[r], ROW_ON);
}

// Номери пінів корпусу матриці 1588BS: рядки 0..7 і стовпці A..H.
const uint8_t MATRIX_ROW_PIN[8] = {9, 14, 8, 12, 1, 7, 2, 5};
const char COL_LETTER[8] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
const uint8_t MATRIX_COL_PIN[8] = {13, 3, 4, 10, 6, 11, 15, 16};

// Друкує ім'я піна так, як воно підписане на платі.
void printPin(uint8_t p) {
    if (p >= A0) {
        Serial.print('A');
        Serial.print(p - A0);
    } else {
        Serial.print('D');
        Serial.print(p);
    }
}

// "рядок 0 (пін матриці 9, Arduino D2)"
void printRowName(uint8_t r) {
    Serial.print(F("рядок "));
    Serial.print(r);
    Serial.print(F(" (пін матриці "));
    Serial.print(MATRIX_ROW_PIN[r]);
    Serial.print(F(", Arduino "));
    printPin(ROW_PIN[r]);
    Serial.print(')');
}

// "стовпець A (пін матриці 13, Arduino D10)"
void printColName(uint8_t c) {
    Serial.print(F("стовпець "));
    Serial.print(COL_LETTER[c]);
    Serial.print(F(" (пін матриці "));
    Serial.print(MATRIX_COL_PIN[c]);
    Serial.print(F(", Arduino "));
    printPin(COL_PIN[c]);
    Serial.print(')');
}

// Режим вимірювання: рядок 0 світиться постійно, без сканування.
// Розірвіть дріт цього рядка й увімкніть амперметр мультиметра
// послідовно (гніздо mA). Очікуємо близько 17-24 мА.
void measureMode() {
    lightRow(0);
    Serial.print(F("ВИМІРЮВАННЯ: "));
    printRowName(0);
    Serial.println(F(" світиться постійно, горять 8 світлодіодів."));
    Serial.println(F("Амперметр послідовно з дротом цього рядка."));
    Serial.println(F("Клавіша q: вихід."));
    while (true) {
        if (Serial.available() && Serial.read() == 'q') {
            break;
        }
    }
    allOff();
    Serial.println(F("Вимірювання завершено."));
}

// Чекає задану кількість мілісекунд і стежить за клавішею h.
void pause(uint16_t ms) {
    uint32_t t0 = millis();
    while (millis() - t0 < ms) {
        if (Serial.available() && Serial.read() == 'h') {
            measureMode();
        }
    }
}

void setup() {
    Serial.begin(115200);
    for (uint8_t i = 0; i < 8; i++) {
        pinMode(ROW_PIN[i], OUTPUT);
        pinMode(COL_PIN[i], OUTPUT);
    }
    allOff();
    Serial.println(F("M1. Тест матриці 8x8. Клавіша h: вимірювання струму."));
    Serial.print(F("Рядки є анодами: "));
    Serial.println(ROWS_ARE_ANODES ? F("так") : F("ні"));
}

void loop() {
    // Крок 1: рядки по одному.
    for (uint8_t r = 0; r < 8; r++) {
        printRowName(r);
        Serial.println();
        lightRow(r);
        pause(800);
    }

    // Крок 2: стовпці по одному.
    for (uint8_t c = 0; c < 8; c++) {
        printColName(c);
        Serial.println();
        lightCol(c);
        pause(800);
    }

    // Крок 3: пробіжка по всіх 64 пікселях.
    Serial.println(F("пробіжка по пікселях"));
    for (uint8_t r = 0; r < 8; r++) {
        for (uint8_t c = 0; c < 8; c++) {
            lightPixel(r, c);
            pause(120);
        }
    }

    allOff();
    pause(500);
}
