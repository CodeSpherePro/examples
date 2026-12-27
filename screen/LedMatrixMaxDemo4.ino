// X4. Анімація на MAX7219
//
// Три анімації змінюють одна одну кожні 8 секунд:
//   0  стрілка біжить вправо
//   1  стрілка біжить вліво
//   2  серце б'ється (малий і великий розмір по черзі)
//
// У минулому відео Arduino сама сканувала рядки щомілісекунди,
// і будь-який delay() ламав картинку. Тут сканує MAX7219, а
// Arduino відсилає 8 команд setRow лише тоді, коли кадр змінився.
// Клавіша d ставить loop() на delay(10000): анімація
// зупиняється, але картинка лишається цілою.
//
// Клавіші монітора порту (115200 бод):
//   n  наступна анімація
//   s  повільніше (стрілка): крок x2
//   f  швидше (стрілка): крок /2
//   d  delay(10000) прямо в loop()

#include <LedControl.h>

const uint8_t DIN_PIN = 11;
const uint8_t CLK_PIN = 13;
const uint8_t CS_PIN  = 10;
const uint8_t BRIGHTNESS = 2;

const bool SWAP_XY = false;   // виставити так само, як у X3
const bool FLIP_X  = false;
const bool FLIP_Y  = false;

LedControl lc(DIN_PIN, CLK_PIN, CS_PIN, 1);

const uint8_t ARROW[8] = {
    0b00001000,
    0b00001100,
    0b00001110,
    0b11111111,
    0b11111111,
    0b00001110,
    0b00001100,
    0b00001000
};

const uint8_t HEART_BIG[8] = {
    0b01100110,
    0b11111111,
    0b11111111,
    0b11111111,
    0b01111110,
    0b00111100,
    0b00011000,
    0b00000000
};

const uint8_t HEART_SMALL[8] = {
    0b00000000,
    0b00100100,
    0b01111110,
    0b01111110,
    0b00111100,
    0b00011000,
    0b00000000,
    0b00000000
};

const uint8_t MODE_COUNT = 3;
const uint32_t MODE_MS = 8000;
const uint16_t HEART_MS = 450;

uint8_t frame[8];
uint8_t mode = 0;
bool big = false;
uint16_t stepMs = 100;
uint32_t lastStep = 0;
uint32_t lastMode = 0;

bool pixel(const uint8_t* img, uint8_t r, uint8_t c) {
    if (FLIP_Y) {
        r = 7 - r;
    }
    if (FLIP_X) {
        c = 7 - c;
    }
    if (SWAP_XY) {
        uint8_t t = r;
        r = c;
        c = t;
    }
    return img[r] & (0x80 >> c);
}

// Відсилає кадр у MAX7219: 8 команд setRow, і все.
void draw() {
    for (uint8_t r = 0; r < 8; r++) {
        uint8_t bits = 0;
        for (uint8_t c = 0; c < 8; c++) {
            if (pixel(frame, r, c)) {
                bits |= 0x80 >> c;
            }
        }
        lc.setRow(0, r, bits);
    }
}

void copyFrame(const uint8_t* source) {
    for (uint8_t i = 0; i < 8; i++) {
        frame[i] = source[i];
    }
}

void startMode(uint8_t m) {
    mode = m;
    lastMode = millis();
    big = false;
    if (m == 2) {
        copyFrame(HEART_SMALL);
    } else {
        copyFrame(ARROW);
    }
    draw();
    Serial.print(F("анімація: "));
    if (m == 0) {
        Serial.println(F("стрілка вправо"));
    } else if (m == 1) {
        Serial.println(F("стрілка вліво"));
    } else {
        Serial.println(F("серце б'ється"));
    }
}

// Один крок анімації. Стрілку зсуваємо на один піксель із
// циклічним переносом: біт, що виходить за край, повертається
// з другого боку.
void animate() {
    if (mode == 0) {
        for (uint8_t i = 0; i < 8; i++) {
            frame[i] = (frame[i] >> 1) | (frame[i] << 7);
        }
    } else if (mode == 1) {
        for (uint8_t i = 0; i < 8; i++) {
            frame[i] = (frame[i] << 1) | (frame[i] >> 7);
        }
    } else {
        big = !big;
        copyFrame(big ? HEART_BIG : HEART_SMALL);
    }
    draw();
}

void handleKey(char k) {
    if (k == 'n') {
        startMode((mode + 1) % MODE_COUNT);
    } else if (k == 's' && stepMs < 800) {
        stepMs *= 2;
        Serial.print(F("крок стрілки, мс: "));
        Serial.println(stepMs);
    } else if (k == 'f' && stepMs > 25) {
        stepMs /= 2;
        Serial.print(F("крок стрілки, мс: "));
        Serial.println(stepMs);
    } else if (k == 'd') {
        Serial.println(F("delay(10000): loop() стоїть 10 секунд"));
        delay(10000);
        Serial.println(F("loop() знову працює"));
        lastStep = millis();
        lastMode = millis();
    }
}

void setup() {
    Serial.begin(115200);
    lc.shutdown(0, false);
    lc.setIntensity(0, BRIGHTNESS);
    lc.clearDisplay(0);
    Serial.println(F("X4. Анімація. Клавіші: n s f d"));
    startMode(0);
}

void loop() {
    if (Serial.available()) {
        handleKey(Serial.read());
    }

    uint32_t now = millis();

    uint16_t interval = (mode == 2) ? HEART_MS : stepMs;
    if (now - lastStep >= interval) {
        lastStep = now;
        animate();
    }

    if (now - lastMode >= MODE_MS) {
        startMode((mode + 1) % MODE_COUNT);
    }
}
