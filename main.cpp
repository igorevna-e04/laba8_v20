#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    string inputFileName, outputFileName;
    int shiftKey;

    cout << "Введите имя исходного файла: ";
    getline(cin, inputFileName);
    cout << "Введите имя выходного файла (для зашифрованного текста): ";
    getline(cin, outputFileName);
    cout << "Введите ключ шифрования (целое число): ";
    cin >> shiftKey;

    ifstream inputFile(inputFileName);
    if (!inputFile) {
        cerr << "Ошибка: не удалось открыть исходный файл." << endl;
        return 1;
    }

    ofstream outputFile(outputFileName);
    if (!outputFile) {
        cerr << "Ошибка: не удалось создать выходной файл." << endl;
        inputFile.close();
        return 1;
    }

    char ch;
    while (inputFile.get(ch)) {
        // Шифруем только буквы
        if (isalpha(ch)) {
            char base = isupper(ch) ? 'A' : 'a';
            ch = static_cast<char>((ch - base + shiftKey) % 26 + base);
        }
        outputFile.put(ch);
    }

    inputFile.close();
    outputFile.close();

    cout << "Шифрование завершено. Результат сохранен в файле: " << outputFileName << endl;

    return 0;
}
