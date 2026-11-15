#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 4;

// R1–R4 → D2–D5
byte rowPins[ROWS] = {2, 3, 4, 5};
// C1–C4 → D6–D9
byte colPins[COLS] = {6, 7, 8, 9};

char keyMap[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

Keypad keypad(
    makeKeymap(keyMap),
    rowPins, colPins,
    ROWS, COLS
);

void setup() {
    Serial.begin(9600);
}

void loop() {
    char key = keypad.getKey();
    if (key != NO_KEY) {
        Serial.print("Натиснуто: ");
        Serial.println(key);
    }
}