#include <iostream>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

const int TABLE_SIZE = 100;
const int MAX_EMPLOYEES = 4;

struct PhoneRecord {
    int phoneNumber;
    int roomNumber;
    string employees[MAX_EMPLOYEES];
    int employeeCount;
    bool isActive; 
};

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            clearInputBuffer();
            return value;
        }
        else {
            cout << "Помилка! Введіть число від " << minVal << " до " << maxVal << ".\n";
            clearInputBuffer();
        }
    }
}

string getValidString(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!value.empty()) {
            return value;
        }
        else {
            cout << "Рядок не може бути порожнім. Спробуйте ще раз.\n";
        }
    }
}

void printRecord(const PhoneRecord& rec) {
    cout << "-----------------------------------\n";
    cout << "Телефон: ";
    if (rec.phoneNumber < 10) cout << "0";
    cout << rec.phoneNumber << "\n";
    cout << "Кімната: " << rec.roomNumber << "\n";
    cout << "Службовці (" << rec.employeeCount << "):\n";
    for (int i = 0; i < rec.employeeCount; ++i) {
        cout << "  - " << rec.employees[i] << "\n";
    }
    cout << "-----------------------------------\n";
}

void addOrEditRecord(PhoneRecord table[]) {
    int phone = getValidInt("Введіть номер телефону (0-99): ", 0, 99);

    if (table[phone].isActive) {
        cout << "Увага: Запис для цього номера вже існує. Він буде перезаписаний.\n";
    }

    table[phone].phoneNumber = phone;
    table[phone].roomNumber = getValidInt("Введіть номер приміщення (1-999): ", 1, 999);
    table[phone].employeeCount = getValidInt("Скільки службовців у кімнаті (1-4)? ", 1, 4);

    for (int i = 0; i < table[phone].employeeCount; ++i) {
        table[phone].employees[i] = getValidString("Введіть ПІБ службовця #" + to_string(i + 1) + ": ");
    }

    table[phone].isActive = true;
    cout << "Запис успішно збережено!\n";
}

void removeRecord(PhoneRecord table[]) {
    int phone = getValidInt("Введіть номер телефону для видалення (0-99): ", 0, 99);
    if (table[phone].isActive) {
        table[phone].isActive = false;
        cout << "Запис успішно видалено!\n";
    }
    else {
        cout << "Помилка: Запису з таким номером не знайдено.\n";
    }
}

void searchByPhone(const PhoneRecord table[]) {
    int phone = getValidInt("Введіть номер телефону для пошуку (0-99): ", 0, 99);
    if (table[phone].isActive) {
        printRecord(table[phone]);
    }
    else {
        cout << "Запису за цим номером не знайдено.\n";
    }
}

void searchByRoom(const PhoneRecord table[]) {
    int room = getValidInt("Введіть номер приміщення для пошуку: ", 1, 999);
    bool found = false;

    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].isActive && table[i].roomNumber == room) {
            cout << "Знайдено телефон: ";
            if (table[i].phoneNumber < 10) cout << "0";
            cout << table[i].phoneNumber << "\n";
            found = true;
        }
    }
    if (!found) cout << "У цьому приміщенні немає зареєстрованих телефонів.\n";
}

void searchByEmployee(const PhoneRecord table[]) {
    string name = getValidString("Введіть ПІБ службовця для пошуку: ");
    bool found = false;

    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].isActive) {
            for (int j = 0; j < table[i].employeeCount; ++j) {
                if (table[i].employees[j].find(name) != string::npos) {
                    cout << "Знайдено збіг!\n";
                    cout << "Телефон: ";
                    if (table[i].phoneNumber < 10) cout << "0";
                    cout << table[i].phoneNumber << ", Кімната: " << table[i].roomNumber << " (" << table[i].employees[j] << ")\n";
                    found = true;
                }
            }
        }
    }
    if (!found) cout << "Службовця не знайдено.\n";
}

void saveToFile(const PhoneRecord table[]) {
    string filename = getValidString("Введіть ім'я файлу для збереження (напр., data.txt): ");
    ofstream fout(filename);

    if (!fout.is_open()) {
        cout << "Помилка відкриття файлу для запису!\n";
        return;
    }

    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].isActive) {
            fout << table[i].phoneNumber << "\n"
                << table[i].roomNumber << "\n"
                << table[i].employeeCount << "\n";
            for (int j = 0; j < table[i].employeeCount; ++j) {
                fout << table[i].employees[j] << "\n";
            }
        }
    }
    fout.close();
    cout << "Базу успішно збережено у файл " << filename << "\n";
}

void loadFromFile(PhoneRecord table[]) {
    string filename = getValidString("Введіть ім'я файлу для завантаження: ");
    ifstream fin(filename);

    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу! Перевірте правильність імені.\n";
        return;
    }

    for (int i = 0; i < TABLE_SIZE; ++i) {
        table[i].isActive = false;
    }

    int phone, room, count;
    string empName;

    while (fin >> phone >> room >> count) {
        fin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        table[phone].phoneNumber = phone;
        table[phone].roomNumber = room;
        table[phone].employeeCount = count;
        table[phone].isActive = true;

        for (int i = 0; i < count; ++i) {
            getline(fin, empName);
            table[phone].employees[i] = empName;
        }
    }
    fin.close();
    cout << "Базу успішно завантажено з файлу " << filename << "\n";
}

void showMenu() {
    cout << "\n=== ТЕЛЕФОННИЙ ДОВІДНИК ПІДПРИЄМСТВА ===\n";
    cout << "1. Додати / Редагувати запис\n";
    cout << "2. Видалити запис\n";
    cout << "3. Пошук: за номером телефону\n";
    cout << "4. Пошук: за номером приміщення\n";
    cout << "5. Пошук: за прізвищем службовця\n";
    cout << "6. Зберегти базу у файл\n";
    cout << "7. Завантажити базу з файлу\n";
    cout << "0. Вихід\n";
    cout << "========================================\n";
}

int main() {
    PhoneRecord hashTable[TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; ++i) {
        hashTable[i].isActive = false;
    }

    int choice;
    do {
        showMenu();
        choice = getValidInt("Ваш вибір: ", 0, 7);

        switch (choice) {
        case 1: addOrEditRecord(hashTable); break;
        case 2: removeRecord(hashTable); break;
        case 3: searchByPhone(hashTable); break;
        case 4: searchByRoom(hashTable); break;
        case 5: searchByEmployee(hashTable); break;
        case 6: saveToFile(hashTable); break;
        case 7: loadFromFile(hashTable); break;
        case 0: cout << "Роботу завершено. До побачення!\n"; break;
        }
    } while (choice != 0);

    return 0;
}