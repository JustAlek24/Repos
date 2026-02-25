/*
3) Дан текстовый файл f1, содержащий текст на английском языке. Подсчитать частоту вхождений в файл каждого слова (регистр значения не имеет). Результат в виде таблицы записать в файл f2.
*/

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <cstdio>
#include <cctype>
#include <cstring>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int MAX_WORDS = 1000;
    const int MAX_WORD_LEN = 100;

    char words[MAX_WORDS][MAX_WORD_LEN];
    int counts[MAX_WORDS] = { 0 };
    int wordCount = 0;

    FILE* f1 = fopen("f1.txt", "r");
    if (f1 == NULL) {
        cout << "Ошибка: файл f1.txt не существует." << endl;
        return 1;
    }

    char ch;
    char currentWord[MAX_WORD_LEN];
    int index = 0;
    bool inWord = false;

    while ((ch = fgetc(f1)) != EOF) {
        if (isalpha(ch)) {
            currentWord[index++] = tolower(ch);
            inWord = true;
        }
        else if (inWord) {
            currentWord[index] = '\0';

            bool found = false;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i], currentWord) == 0) {
                    counts[i]++;
                    found = true;
                    break;
                }
            }

            if (!found && wordCount < MAX_WORDS) {
                strcpy(words[wordCount], currentWord);
                counts[wordCount] = 1;
                wordCount++;
            }

            index = 0;
            inWord = false;
        }
    }

    if (inWord && index > 0) {
        currentWord[index] = '\0';

        bool found = false;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i], currentWord) == 0) {
                counts[i]++;
                found = true;
                break;
            }
        }

        if (!found && wordCount < MAX_WORDS) {
            strcpy(words[wordCount], currentWord);
            counts[wordCount] = 1;
            wordCount++;
        }
    }

    fclose(f1);

    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char tempWord[MAX_WORD_LEN];
                strcpy(tempWord, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], tempWord);

                int tempCount = counts[i];
                counts[i] = counts[j];
                counts[j] = tempCount;
            }
        }
    }

    FILE* f2 = fopen("f2.txt", "w");

    if (f2 == NULL) {
        cout << "Ошибка: не удалось создать файл f2.txt." << endl;
        return 1;
    }

    fprintf(f2, "Слово | Количество\n");
    fprintf(f2, "------------------\n");

    for (int i = 0; i < wordCount; i++) {
        fprintf(f2, "%-6s | %d\n", words[i], counts[i]);
    }

    fclose(f2);

    cout << "Файл f2.txt успешно сохранён.\n";

    return 0;
}