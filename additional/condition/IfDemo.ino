// Робот-сортувальник: умовний оператор if
//
// Коробку вводимо в моніторі порту (115200 бод, «Новий рядок»):
//   60    коробка розміром 60
//   60r   червона коробка
//   60h   важка коробка
//   30rh  маленька, червона і важка
//   ?     невідомий предмет (усе, що не починається з числа більше 0)


const int BIG_SIZE = 50;   // більше 50 — велика коробка

int boxSize = 0;      // 0 — невідомий предмет
bool isRed = false;
bool isHeavy = false;

void setup() {
    Serial.begin(115200);
    Serial.println("Робот готовий. Введіть коробку: 30, 60, 60r, 60h ...");
}

void loop() {
    if (Serial.available() > 0) {
        readBox();
        printBox();

        sortTwoWays();
        sortWrongOrder();
        sortRightOrder();
        pickSmallNotRed();
        chooseSpeed();
        assignTrap();   // останньою: вона псує boxSize
    }
}

void readBox() {
    String line = Serial.readStringUntil('\n');
    line.trim();
    line.toLowerCase();

    boxSize = line.toInt();          // "60r" -> 60, "?" -> 0
    isRed = line.indexOf('r') >= 0;
    isHeavy = line.indexOf('h') >= 0;
}

void printBox() {
    Serial.println();
    if (boxSize <= 0) {
        Serial.println("--- Невідомий предмет ---");
        return;
    }
    Serial.print("--- Коробка: ");
    Serial.print(boxSize);
    if (isRed) Serial.print(", червона");
    if (isHeavy) Serial.print(", важка");
    Serial.println(" ---");
}

// Пастка: одинарний знак = присвоює, а не порівнює
void assignTrap() {
    if (boxSize = 5) {
        Serial.println("assignTrap:      розмір дорівнює 5?!");
    }
    Serial.print("assignTrap:      а розмір тепер ");
    Serial.println(boxSize);
}

// if-else: два шляхи
void sortTwoWays() {
    bool isBigBox = boxSize > BIG_SIZE;

    Serial.print("sortTwoWays:     ");
    if (isBigBox) {
        Serial.println("ліворуч, на палету");
    } else {
        Serial.println("праворуч, на полицю");
    }
}

// else if: спершу розмір, потім колір — помилка
void sortWrongOrder() {
    Serial.print("sortWrongOrder:  ");
    if (boxSize > BIG_SIZE) {
        Serial.println("на палету");
    } else if (isRed) {
        Serial.println("в контейнер огляду");
    } else if (boxSize > 0) {
        Serial.println("на полицю");
    } else {
        Serial.println("в брак");
    }
}

// else if: спершу колір, потім розмір — правильно
void sortRightOrder() {
    Serial.print("sortRightOrder:  ");
    if (isRed) {
        Serial.println("в контейнер огляду");
    } else if (boxSize > BIG_SIZE) {
        Serial.println("на палету");
    } else if (boxSize > 0) {
        Serial.println("на полицю");
    } else {
        Serial.println("в брак");
    }
}

// && і !: маленька І НЕ червона
void pickSmallNotRed() {
    bool isSmallBox = boxSize > 0 && boxSize <= BIG_SIZE;

    Serial.print("pickSmallNotRed: ");
    if (isSmallBox && !isRed) {
        Serial.println("беру");
    } else {
        Serial.println("пропускаю");
    }
}

// Тернарний оператор поруч з if-else
void chooseSpeed() {
    int speedIf;
    if (isHeavy) {
        speedIf = 50;
    } else {
        speedIf = 100;
    }

    int speedTernary = isHeavy ? 50 : 100;

    Serial.print("chooseSpeed:     if-else ");
    Serial.print(speedIf);
    Serial.print(" %, тернарний ");
    Serial.print(speedTernary);
    Serial.println(" %");
}
