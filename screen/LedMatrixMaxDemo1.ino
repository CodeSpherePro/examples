// X1. Перше світло: модуль MAX7219 + матриця 1088AS
//
// Бібліотека: LedControl (Eberhard Fahle), Менеджер бібліотек.
//
// Підключення до гребінки IN модуля:
//   VCC -> 5V, GND -> GND, DIN -> D11, CS -> D10, CLK -> D13
//
// Після ввімкнення живлення MAX7219 стоїть у режимі shutdown:
// дані приймає, але нічого не показує. Конструктор LedControl
// теж ставить модуль у shutdown. Тому скетч навмисно стартує
// "сплячим": пробіжка по пікселях уже йде, а матриця темна.
// Клавіша w викликає lc.shutdown(0, false), і матриця одразу
// показує все, що встигло записатися.
//
// Клавіші монітора порту (115200 бод):
//   w  розбудити: lc.shutdown(0, false)
//   z  приспати:  lc.shutdown(0, true)  (картинка зберігається)
//   o  тест орієнтації: верхній рядок + лівий стовпець (літера Г)
//   r  знову пробіжка по пікселях

#include <LedControl.h>

const uint8_t DIN_PIN = 11;
const uint8_t CLK_PIN = 13;
const uint8_t CS_PIN  = 10;
const uint8_t BRIGHTNESS = 2;     // 0..15; для камери краще тьмяніше
const uint16_t STEP_MS = 80;      // пауза між пікселями пробіжки

LedControl lc(DIN_PIN, CLK_PIN, CS_PIN, 1);

bool walking = true;
uint8_t pos = 0;                  // 0..63: рядок = pos / 8, стовпець = pos % 8
uint32_t lastStep = 0;

void startWalk() {
    walking = true;
    pos = 0;
    lc.clearDisplay(0);
    Serial.println(F("пробіжка: зліва направо, згори донизу"));
}

void showOrientationTest() {
    walking = false;
    lc.clearDisplay(0);
    lc.setRow(0, 0, 0b11111111);
    lc.setColumn(0, 0, 0b11111111);
    Serial.println(F("тест орієнтації: має світитися верхній рядок"));
    Serial.println(F("і лівий стовпець, літера Г. Якщо інакше,"));
    Serial.println(F("запишіть, як саме, і виставте SWAP_XY / FLIP_X /"));
    Serial.println(F("FLIP_Y у скетчах X3 і X4."));
}

void handleKey(char k) {
    if (k == 'w') {
        lc.shutdown(0, false);
        Serial.println(F("shutdown(0, false): модуль працює"));
    } else if (k == 'z') {
        lc.shutdown(0, true);
        Serial.println(F("shutdown(0, true): модуль спить, дані зберігаються"));
    } else if (k == 'o') {
        showOrientationTest();
    } else if (k == 'r') {
        startWalk();
    }
}

void setup() {
    Serial.begin(115200);
    lc.setIntensity(0, BRIGHTNESS);
    lc.clearDisplay(0);
    Serial.println(F("X1. Перше світло. Клавіші: w z o r"));
    Serial.println(F("модуль у режимі shutdown: дані йдуть, матриця темна."));
    Serial.println(F("натисніть w"));
    startWalk();
}

void loop() {
    if (Serial.available()) {
        handleKey(Serial.read());
    }

    if (walking && millis() - lastStep >= STEP_MS) {
        lastStep = millis();
        uint8_t row = pos / 8;
        uint8_t col = pos % 8;
        if (col == 0) {
            Serial.print(F("рядок "));
            Serial.println(row);
        }
        lc.setLed(0, row, col, true);
        pos++;
        if (pos == 64) {
            delay(500);
            startWalk();
        }
    }
}
