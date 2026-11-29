// Дробова частина зникає без попередження
int a = 3.7;
// 300 не влізає в byte, виходить 44
byte b = 300;

// Крок 2: розкоментуйте обидва рядки
//int c{3.7};
//byte d{300};

void setup() {
    Serial.begin(115200);
    Serial.println(a);
    Serial.println(b);
}

void loop() {}
