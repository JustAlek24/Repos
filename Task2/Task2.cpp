/*
2) Для заданной последовательности целых чисел определить количество участков монотонного убывания ее значений.
*/

#include <iostream>
#include <clocale>
#include <string>
#include <sstream>
#include <limits>
using namespace std;

int getSequenceSize();
int* createSequence(int size);
void fillSequence(int* sequence, int size);
int countDecreasingRegions(int* sequence, int size);
void printResult(int* sequence, int size, int regionsCount);

int main() {
    setlocale(LC_ALL, "Rus");

    int size = getSequenceSize();
    int* sequence = createSequence(size);

    fillSequence(sequence, size);
    int regionsCount = countDecreasingRegions(sequence, size);
    printResult(sequence, size, regionsCount);

    delete[] sequence;
    return 0;
}

int getSequenceSize() {
    int size = 0;
    bool valid = false;

    while (!valid) {
        cout << "Введите количество элементов в последовательности (не менее 2):\t";

        if (cin >> size) {
            if (cin.peek() == '\n' && size >= 2) {
                valid = true;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                cout << "Ошибка. Введите целое число не менее 2." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        else {
            cout << "Валидность ввода нарушена. Введите целое число." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    return size;
}

int* createSequence(int size) {
    return new int[size];
}

void fillSequence(int* sequence, int size) {
    cout << "\nВведите элементы последовательности:" << endl;

    for (int i = 0; i < size; i++) {
        bool valid = false;
        while (!valid) {
            cout << "Элемент " << i + 1 << ":\t";
            string input;

            if (getline(cin, input)) {
                stringstream streamInput(input);
                if (streamInput >> sequence[i]) {
                    streamInput >> ws;
                    if (streamInput.eof()) {
                        valid = true;
                    }
                    else {
                        cout << "Ошибка. Обнаружены лишние символы." << endl;
                    }
                }
                else {
                    cout << "Ошибка. Введите целое число." << endl;
                }
            }
            else {
                cout << "Ошибка чтения. Повторите ввод." << endl;
                cin.clear();
            }
        }
    }
}

int countDecreasingRegions(int* sequence, int size) {
    if (size < 2) {
        return 0;
    }

    int count = 0;
    bool inDecreasingRegion = false;

    for (int i = 1; i < size; i++) {
        if (sequence[i] < sequence[i - 1]) {
            if (!inDecreasingRegion) {
                count++;
                inDecreasingRegion = true;
            }
        }
        else {
            inDecreasingRegion = false;
        }
    }

    return count;
}

void printResult(int* sequence, int size, int regionsCount) {
    cout << "\nВведенная последовательность: ";

    for (int i = 0; i < size; i++) {
        cout << sequence[i];
        if (i < size - 1) {
            cout << " ";
        }
    }

    cout << " " << endl;
    cout << "\nКоличество участков монотонного убывания: " << regionsCount << endl;
}