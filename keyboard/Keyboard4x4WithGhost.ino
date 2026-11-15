const byte ROWS = 4;
const byte COLS = 4;
const byte rowPins[ROWS] = {2, 3, 4, 5};
const byte colPins[COLS] = {6, 7, 8, 9};
const char keyMap[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};
String last = "";

void setup() {
    Serial.begin(9600);
    for (byte r = 0; r < ROWS; r++)
        pinMode(rowPins[r], INPUT_PULLUP);
    for (byte c = 0; c < COLS; c++)
        pinMode(colPins[c], INPUT);
}

void loop() {
    String now = "";
    for (byte c = 0; c < COLS; c++) {
        pinMode(colPins[c], OUTPUT);
        digitalWrite(colPins[c], LOW);
        delayMicroseconds(5);
        for (byte r = 0; r < ROWS; r++)
            if (digitalRead(rowPins[r]) == LOW) now += keyMap[r][c];

        digitalWrite(colPins[c], HIGH);
        pinMode(colPins[c], INPUT);
    }
    if (now != last) {
        last = now;
        if (now.length()) {
            Serial.print("Натиснуто: ");
            Serial.println(now);
        }
    }
}
