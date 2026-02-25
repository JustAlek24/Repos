/*
6) Описать структуру, содержащую информацию о библиотеке. 
Поля структуры должны включать информацию о названии книги, 
ФИО авторов, наименовние издательства, год издания, количество 
страниц, количество иллюстраций, стоимость и т.п. Создать файл 
данных, содержащий сведения о нескольких книгах. Написать программу, 
позволяющую добавлять новые книги (с сохранением данных в файл), 
а также выбирать и выводить необходимую информацию об имеющихся 
книгах на экран. Например, вывести список произведений конкретного автора. 
Формы запросов придумать самостоятельно.
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <locale>
#include <windows.h>

using namespace std;

struct Author {
    string lastName;
    string firstName;
    string middleName;
};

struct Book {
    string title;
    vector<Author> authors;
    string publisher;
    int year;
    int pages;
    int illustrations;
    double price;
};

string removeBOM(const string& str) {
    if (str.length() >= 3 &&
        static_cast<unsigned char>(str[0]) == 0xEF &&
        static_cast<unsigned char>(str[1]) == 0xBB &&
        static_cast<unsigned char>(str[2]) == 0xBF) {
        return str.substr(3);
    }
    return str;
}

void addBook(vector<Book>& books) {
    Book newBook;
    cout << "\nДобавление новой книги" << endl;

    cin.ignore();
    cout << "Название книги: ";
    getline(cin, newBook.title);

    cout << "Издательство: ";
    getline(cin, newBook.publisher);

    cout << "Год издания: ";
    cin >> newBook.year;

    cout << "Количество страниц: ";
    cin >> newBook.pages;

    cout << "Количество иллюстраций: ";
    cin >> newBook.illustrations;

    cout << "Стоимость: ";
    cin >> newBook.price;
    cin.ignore();

    int numAuthors;
    cout << "Количество авторов: ";
    cin >> numAuthors;
    cin.ignore();

    for (int i = 0; i < numAuthors; i++) {
        Author author;
        cout << "Автор " << i + 1 << ":" << endl;
        cout << "  Фамилия: ";
        getline(cin, author.lastName);
        cout << "  Имя: ";
        getline(cin, author.firstName);
        cout << "  Отчество: ";
        getline(cin, author.middleName);
        newBook.authors.push_back(author);
    }

    books.push_back(newBook);
    cout << "Книга добавлена." << endl;
}

void displayAllBooks(const vector<Book>& books) {
    if (books.empty()) {
        cout << "Нет данных о книгах." << endl;
        return;
    }

    cout << "\nСписок всех книг" << endl;
    cout << "=============================================" << endl;
    for (size_t i = 0; i < books.size(); i++) {
        const Book& b = books[i];
        cout << i + 1 << ". " << b.title << endl;
        cout << "   Автор(ы): ";
        for (size_t j = 0; j < b.authors.size(); j++) {
            cout << b.authors[j].lastName << " "
                << b.authors[j].firstName[0] << ". "
                << b.authors[j].middleName[0] << ".";
            if (j < b.authors.size() - 1) cout << ", ";
        }
        cout << "\n   Издательство: " << b.publisher
            << "\n   Год: " << b.year
            << "\n   Страниц: " << b.pages
            << "\n   Иллюстраций: " << b.illustrations
            << "\n   Цена: " << b.price << " руб." << endl << endl;
    }
}

void findBooksByAuthor(const vector<Book>& books) {
    if (books.empty()) {
        cout << "Нет данных о книгах." << endl;
        return;
    }

    string lastName;
    cout << "\nПоиск книг по автору" << endl;
    cout << "Введите фамилию автора: ";
    cin >> lastName;

    bool found = false;
    cout << "\nКниги автора " << lastName << ":" << endl;
    cout << "=============================================" << endl;

    for (const Book& b : books) {
        for (const Author& a : b.authors) {
            if (a.lastName == lastName) {
                cout << "Название: " << b.title << endl;
                cout << "Автор(ы): ";
                for (size_t j = 0; j < b.authors.size(); j++) {
                    cout << b.authors[j].lastName << " "
                        << b.authors[j].firstName[0] << ". "
                        << b.authors[j].middleName[0] << ".";
                    if (j < b.authors.size() - 1) cout << ", ";
                }
                cout << "\nИздательство: " << b.publisher
                    << "\nГод: " << b.year
                    << "\nСтраниц: " << b.pages
                    << "\nЦена: " << b.price << " руб." << endl << endl;
                found = true;
                break;
            }
        }
    }

    if (!found) {
        cout << "Книги автора " << lastName << " не найдены." << endl;
    }
}

void findBooksByPublisher(const vector<Book>& books) {
    if (books.empty()) {
        cout << "Нет данных о книгах." << endl;
        return;
    }

    string publisher;
    cout << "\nПоиск книг по издательству" << endl;
    cout << "Введите название издательства: ";
    cin.ignore();
    getline(cin, publisher);

    bool found = false;
    cout << "\nКниги издательства " << publisher << ":" << endl;
    cout << "=============================================" << endl;

    for (const Book& b : books) {
        if (b.publisher == publisher) {
            cout << "Название: " << b.title << endl;
            cout << "Автор(ы): ";
            for (size_t j = 0; j < b.authors.size(); j++) {
                cout << b.authors[j].lastName << " "
                    << b.authors[j].firstName[0] << ". "
                    << b.authors[j].middleName[0] << ".";
                if (j < b.authors.size() - 1) cout << ", ";
            }
            cout << "\nГод: " << b.year
                << "\nСтраниц: " << b.pages
                << "\nЦена: " << b.price << " руб." << endl << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Книги издательства " << publisher << " не найдены." << endl;
    }
}

void findBooksByYearRange(const vector<Book>& books) {
    if (books.empty()) {
        cout << "Нет данных о книгах." << endl;
        return;
    }

    int startYear, endYear;
    cout << "\nПоиск книг по году издания" << endl;
    cout << "Введите начальный год: ";
    cin >> startYear;
    cout << "Введите конечный год: ";
    cin >> endYear;

    bool found = false;
    cout << "\nКниги изданные с " << startYear << " по " << endYear << " год:" << endl;
    cout << "=============================================" << endl;

    for (const Book& b : books) {
        if (b.year >= startYear && b.year <= endYear) {
            cout << "Название: " << b.title << endl;
            cout << "Автор(ы): ";
            for (size_t j = 0; j < b.authors.size(); j++) {
                cout << b.authors[j].lastName << " "
                    << b.authors[j].firstName[0] << ". "
                    << b.authors[j].middleName[0] << ".";
                if (j < b.authors.size() - 1) cout << ", ";
            }
            cout << "\nИздательство: " << b.publisher
                << "\nГод: " << b.year
                << "\nСтраниц: " << b.pages
                << "\nЦена: " << b.price << " руб." << endl << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Книги за указанный период не найдены." << endl;
    }
}

void findBooksByPriceRange(const vector<Book>& books) {
    if (books.empty()) {
        cout << "Нет данных о книгах." << endl;
        return;
    }

    double minPrice, maxPrice;
    cout << "\nПоиск книг по цене" << endl;
    cout << "Введите минимальную цену: ";
    cin >> minPrice;
    cout << "Введите максимальную цену: ";
    cin >> maxPrice;

    bool found = false;
    cout << "\nКниги в ценовом диапазоне " << minPrice << " - " << maxPrice << " руб.:" << endl;
    cout << "=============================================" << endl;

    for (const Book& b : books) {
        if (b.price >= minPrice && b.price <= maxPrice) {
            cout << "Название: " << b.title << endl;
            cout << "Автор(ы): ";
            for (size_t j = 0; j < b.authors.size(); j++) {
                cout << b.authors[j].lastName << " "
                    << b.authors[j].firstName[0] << ". "
                    << b.authors[j].middleName[0] << ".";
                if (j < b.authors.size() - 1) cout << ", ";
            }
            cout << "\nИздательство: " << b.publisher
                << "\nГод: " << b.year
                << "\nСтраниц: " << b.pages
                << "\nЦена: " << b.price << " руб." << endl << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Книги в указанном ценовом диапазоне не найдены." << endl;
    }
}

void deleteBook(vector<Book>& books) {
    if (books.empty()) {
        cout << "Нет данных о книгах." << endl;
        return;
    }

    cout << "\nСписок книг для удаления" << endl;
    cout << "=============================================" << endl;
    for (size_t i = 0; i < books.size(); i++) {
        const Book& b = books[i];
        cout << i + 1 << ". " << b.title << " (";
        for (size_t j = 0; j < b.authors.size(); j++) {
            cout << b.authors[j].lastName;
            if (j < b.authors.size() - 1) cout << ", ";
        }
        cout << ") - " << b.publisher << " - " << b.year << " год" << endl;
    }

    int choice;
    cout << "\nВведите номер книги для удаления (0 для отмены): ";
    cin >> choice;

    if (choice == 0) {
        cout << "Удаление отменено." << endl;
        return;
    }

    if (choice < 1 || choice > static_cast<int>(books.size())) {
        cout << "Неверный номер книги!" << endl;
        return;
    }
    else {
        books.erase(books.begin() + choice - 1);
        cout << "Книга успешно удалена!" << endl;
    }
}

void saveToFile(const vector<Book>& books, const string& filename) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    for (const Book& b : books) {
        file << b.title << "|" << b.publisher << "|"
            << b.year << "|" << b.pages << "|"
            << b.illustrations << "|" << b.price << "|"
            << b.authors.size();

        for (const Author& a : b.authors) {
            file << "|" << a.lastName << "|" << a.firstName << "|" << a.middleName;
        }
        file << endl;
    }

    file.close();
    cout << "Данные сохранены в файл!" << endl;
}

void loadFromFile(vector<Book>& books, const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Файл не найден. Будет создан новый." << endl;
        return;
    }

    books.clear();
    string line;
    bool firstLine = true;

    while (getline(file, line)) {
        if (line.empty()) continue;

        if (firstLine) {
            line = removeBOM(line);
            firstLine = false;
        }

        Book b;
        size_t pos = 0;
        string token;
        int field = 0;
        int numAuthors = 0;

        while ((pos = line.find('|')) != string::npos) {
            token = line.substr(0, pos);

            switch (field) {
            case 0: b.title = token; break;
            case 1: b.publisher = token; break;
            case 2: b.year = stoi(token); break;
            case 3: b.pages = stoi(token); break;
            case 4: b.illustrations = stoi(token); break;
            case 5: b.price = stod(token); break;
            case 6: numAuthors = stoi(token); break;
            default:
                if (field > 6) {
                    Author a;
                    a.lastName = token;

                    pos = line.find('|');
                    token = line.substr(0, pos);
                    a.firstName = token;
                    line.erase(0, pos + 1);

                    pos = line.find('|');
                    token = line.substr(0, pos);
                    a.middleName = token;
                    line.erase(0, pos + 1);

                    b.authors.push_back(a);
                    field += 2;
                }
                break;
            }

            line.erase(0, pos + 1);
            field++;
        }

        books.push_back(b);
    }

    file.close();
    if (!books.empty()) {
        cout << "Данные загружены из файла. Загружено книг: " << books.size() << endl;
    }
}

void displayMenu() {
    cout << "\nБиблиотека книг" << endl;
    cout << "1. Добавить новую книгу" << endl;
    cout << "2. Показать все книги" << endl;
    cout << "3. Поиск книг по автору" << endl;
    cout << "4. Поиск книг по издательству" << endl;
    cout << "5. Поиск книг по году издания" << endl;
    cout << "6. Поиск книг по цене" << endl;
    cout << "7. Удалить книгу" << endl;
    cout << "8. Сохранить данные" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Rus");

    vector<Book> books;
    const string filename = "books.txt";
    int choice;

    loadFromFile(books, filename);

    do {
        displayMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            addBook(books);
            break;
        case 2:
            displayAllBooks(books);
            break;
        case 3:
            findBooksByAuthor(books);
            break;
        case 4:
            findBooksByPublisher(books);
            break;
        case 5:
            findBooksByYearRange(books);
            break;
        case 6:
            findBooksByPriceRange(books);
            break;
        case 7:
            deleteBook(books);
            break;
        case 8:
            saveToFile(books, filename);
            break;
        case 0:
            cout << "Выход из программы." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);

    return 0;
}