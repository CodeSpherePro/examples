const byte KEYPAD_PIN = A0;

const char keyNames[16] = {'1','2','3','A',
    '4','5','6','B',
    '7','8','9','C',
    '*','0','#','D'};

int keyValues[16];
int idleValue;

bool isPressed() {
    return analogRead(KEYPAD_PIN) < idleValue - 50;
}

int readAverage() {
    long sum = 0;
    for (byte i = 0; i < 20; i++) {
        sum += analogRead(KEYPAD_PIN);
        delay(5);
    }
    return sum / 20;
}

void setup() {
    Serial.begin(9600);
    delay(500);

    idleValue = readAverage();
    Serial.print("Значення спокою: ");
    Serial.println(idleValue);

    for (byte i = 0; i < 16; i++) {
        Serial.print("Натисніть [ ");
        Serial.print(keyNames[i]);
        Serial.print(" ] ... ");

        while (!isPressed()) {}        // чекаємо натискання
        delay(250);                    // даємо контакту «сісти»
        keyValues[i] = readAverage();
        Serial.println(keyValues[i]);

        while (isPressed()) {}         // чекаємо відпускання
        delay(200);
    }

    Serial.println();
    Serial.print("const int keyValues[16] = {");
    for (byte i = 0; i < 16; i++) {
        Serial.print(keyValues[i]);
        if (i < 15) Serial.print(", ");
    }
    Serial.println("};");
}

void loop() {}