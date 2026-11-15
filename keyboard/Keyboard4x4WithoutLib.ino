const byte ROWS = 4;
const byte COLS = 4;

// R1–R4 → D2–D5
const byte rowPins[ROWS] = {2, 3, 4, 5};

// C1–C4 → D6–D9
const byte colPins[COLS] = {6, 7, 8, 9};

const char keyMap[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

const unsigned long debounceMs = 10;
char lastRaw = '\0';
char stable = '\0';
unsigned long changedAt = 0;

void setup() {
    Serial.begin(9600);
    for (byte r = 0; r < ROWS; r++)
    pinMode(rowPins[r], INPUT_PULLUP);

    for (byte c = 0; c < COLS; c++)
    pinMode(colPins[c], INPUT);
}

// Сканування: клавіша або '\0'
char readRawKey() {
    char key = '\0';
    for (byte c = 0; c < COLS && !key; c++) {
        pinMode(colPins[c], OUTPUT);
        digitalWrite(colPins[c], LOW);
        delayMicroseconds(5);
        for (byte r = 0; r < ROWS; r++) {
            if (digitalRead(rowPins[r]) == LOW) {
                key = keyMap[r][c];
                break;
            }
        }

        digitalWrite(colPins[c], HIGH);
        pinMode(colPins[c], INPUT);
    }
    return key;
}

// Клавіша після антибрязкоту
char getKey() {
    char raw = readRawKey();
    unsigned long now = millis();
    if (raw != lastRaw) {
        lastRaw = raw;
        changedAt = now;
    }

    bool ready = now - changedAt >= debounceMs;

    if (ready && raw != stable) {
        stable = raw;
        if (stable != '\0') return stable;
    }

    return '\0';
}

void loop() {
    char key = getKey();
    if (key != '\0') {
        Serial.print("Натиснуто: ");
        Serial.println(key);
    }
}