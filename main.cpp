#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
#include <cctype>

using namespace std;

const string RUS_UPPER = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
const string RUS_LOWER = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
const string ENG_UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string ENG_LOWER = "abcdefghijklmnopqrstuvwxyz";

// Поиск позиции символа в алфавите
int findCharIndex(char c, const string& alphabet) {
    size_t pos = alphabet.find(c);
    if (pos == string::npos) return -1;
    return static_cast<int>(pos);
}

// Шифрование/дешифрование одного символа
char shiftChar(char c, int shift, bool encrypt) {
    string upper, lower;

    if (findCharIndex(c, RUS_LOWER) != -1 || findCharIndex(c, RUS_UPPER) != -1) {
        upper = RUS_UPPER;
        lower = RUS_LOWER;
    } else if (findCharIndex(c, ENG_LOWER) != -1 || findCharIndex(c, ENG_UPPER) != -1) {
        upper = ENG_UPPER;
        lower = ENG_LOWER;
    } else {
        return c; // Не буква — возвращаем как есть
    }

    int alphabetSize = static_cast<int>(lower.size());
    int idx = findCharIndex(c, lower);
    bool isUpper = false;

    if (idx == -1) {
        idx = findCharIndex(c, upper);
        isUpper = true;
    }

    int newIdx;
    if (encrypt) {
        newIdx = (idx + shift) % alphabetSize;
    } else {
        newIdx = (idx - shift + alphabetSize) % alphabetSize;
    }

    return isUpper ? upper[newIdx] : lower[newIdx];
}

// Получить сдвиг для текущего символа ключа (только буквы)
int getKeyShift(char keyChar) {
    int idx = findCharIndex(keyChar, RUS_LOWER);
    if (idx != -1) return idx;

    idx = findCharIndex(keyChar, RUS_UPPER);
    if (idx != -1) return idx;

    idx = findCharIndex(keyChar, ENG_LOWER);
    if (idx != -1) return idx;

    idx = findCharIndex(keyChar, ENG_UPPER);
    if (idx != -1) return idx;

    return 0;
}

// Основная функция шифрования/дешифрования
string processText(const string& text, const string& key, bool encrypt) {
    string result = text;
    size_t keyIndex = 0;

    for (size_t i = 0; i < result.size(); i++) {
        char c = result[i];

        if (isalpha(static_cast<unsigned char>(c)) ||
            findCharIndex(c, RUS_LOWER) != -1 ||
            findCharIndex(c, RUS_UPPER) != -1) {

            int shift = getKeyShift(key[keyIndex % key.size()]);
            result[i] = shiftChar(c, shift, encrypt);
            keyIndex++;
        }
    }

    return result;
}

// Чтение файла целиком
string readFile(const string& filename) {
    ifstream file(filename);
    if (!file) {
        throw runtime_error("Не удалось открыть файл для чтения!");
    }

    string content, line;
    while (getline(file, line)) {
        content += line;
        if (!file.eof()) content += "\n";
    }

    file.close();
    return content;
}

// Запись файла целиком
void writeFile(const string& filename, const string& content) {
    ofstream file(filename);
    if (!file) {
        throw runtime_error("Не удалось открыть файл для записи!");
    }

    file << content;
    file.close();
}

int main() {
    setlocale(LC_ALL, "Russian");

    string inputFile, outputFile, key;

    cout << "=== ШИФР ВИЖЕНЕРА ===" << endl;

    cout << "Введите имя исходного файла: ";
    cin >> inputFile;

    cout << "Введите имя выходного файла: ";
    cin >> outputFile;

    cout << "Введите ключ (только буквы): ";
    cin >> key;

    if (key.empty()) {
        cout << "Ошибка: ключ не может быть пустым!" << endl;
        return 1;
    }

    cout << "Выберите действие:" << endl;
    cout << "1. Зашифровать" << endl;
    cout << "2. Расшифровать" << endl;
    cout << "Ваш выбор: ";

    int choice;
    cin >> choice;

    try {
        string text = readFile(inputFile);
        bool encrypt = (choice == 1);

        string result = processText(text, key, encrypt);
        writeFile(outputFile, result);

        cout << "Операция завершена успешно!" << endl;
        cout << "Результат сохранен в файл: " << outputFile << endl;
    } catch (const exception& e) {
        cout << "ОШИБКА: " << e.what() << endl;
        return 1;
    }

    return 0;
}
