/*
7) Написать абстрактный класс «Магазин канцелярских товаров». 
На его основе реализовать классы «Ручки», «Тетрадки», «Альбомы» и т.п. 
Написать программу, демонстрирующую работу с этими классами.
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <windows.h>
#include <locale>

using namespace std;

void setupRussianConsole() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
}

// Абстрактный класс Канцелярский товар
class StationeryItem {
protected:
    string name;
    string brand;
    double price;
    int quantity;

public:
    StationeryItem(const string& name, const string& brand, double price, int quantity)
        : name(name), brand(brand), price(price), quantity(quantity) {
    }

    virtual ~StationeryItem() {}

    virtual void displayInfo() const = 0;
    virtual double calculateTotalCost() const = 0;
    virtual string getType() const = 0;
    virtual void useItem(int amount = 1) = 0;

    string getName() const { return name; }
    string getBrand() const { return brand; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
};

// Класс Ручки
class Pen : public StationeryItem {
private:
    string inkColor;
    string tipSize;
    bool isRefillable;

public:
    Pen(const string& name, const string& brand, double price, int quantity,
        const string& inkColor, const string& tipSize, bool refillable = false)
        : StationeryItem(name, brand, price, quantity),
        inkColor(inkColor), tipSize(tipSize), isRefillable(refillable) {
    }

    void displayInfo() const override {
        cout << "РУЧКА: " << name << endl;
        cout << "   Бренд: " << brand << endl;
        cout << "   Цвет чернил: " << inkColor << endl;
        cout << "   Толщина стержня: " << tipSize << endl;
        cout << "   Цена за шт: " << price << " руб." << endl;
        cout << "   Количество: " << quantity << " шт." << endl;
        cout << "   Сменный стержень: " << (isRefillable ? "да" : "нет") << endl;
    }

    double calculateTotalCost() const override {
        return quantity * price;
    }

    string getType() const override { return "Ручка"; }

    void useItem(int amount = 1) override {
        if (amount > quantity) {
            cout << "Недостаточно ручек на складе!" << endl;
            return;
        }
        quantity -= amount;
        cout << "Использовано " << amount << " ручек. Осталось: " << quantity << endl;
    }
};

// Класс Тетради
class Notebook : public StationeryItem {
private:
    int pageCount;
    string paperType;
    string coverType;
    bool isRuled;

public:
    Notebook(const string& name, const string& brand, double price, int quantity,
        int pages, const string& paperType, const string& cover, bool ruled = true)
        : StationeryItem(name, brand, price, quantity),
        pageCount(pages), paperType(paperType), coverType(cover), isRuled(ruled) {
    }

    void displayInfo() const override {
        cout << "ТЕТРАДЬ: " << name << endl;
        cout << "   Бренд: " << brand << endl;
        cout << "   Количество листов: " << pageCount << endl;
        cout << "   Тип бумаги: " << paperType << endl;
        cout << "   Тип обложки: " << coverType << endl;
        cout << "   Линовка: " << (isRuled ? "в линию" : "в клетку") << endl;
        cout << "   Цена за шт: " << price << " руб." << endl;
        cout << "   Количество: " << quantity << " шт." << endl;
    }

    double calculateTotalCost() const override {
        return quantity * price;
    }

    string getType() const override { return "Тетрадь"; }

    void useItem(int amount = 1) override {
        if (amount > quantity) {
            cout << "Недостаточно тетрадей на складе!" << endl;
            return;
        }
        quantity -= amount;
        cout << "Использовано " << amount << " тетрадей. Осталось: " << quantity << endl;
    }
};

// Класс Альбомы
class Album : public StationeryItem {
private:
    string size;
    int sheetCount;
    string paperWeight;
    bool isSpiralBound;

public:
    Album(const string& name, const string& brand, double price, int quantity,
        const string& size, int sheets, const string& weight, bool spiral = true)
        : StationeryItem(name, brand, price, quantity),
        size(size), sheetCount(sheets), paperWeight(weight), isSpiralBound(spiral) {
    }

    void displayInfo() const override {
        cout << "АЛЬБОМ: " << name << endl;
        cout << "   Бренд: " << brand << endl;
        cout << "   Размер: " << size << endl;
        cout << "   Количество листов: " << sheetCount << endl;
        cout << "   Плотность бумаги: " << paperWeight << endl;
        cout << "   Тип крепления: " << (isSpiralBound ? "спираль" : "клей") << endl;
        cout << "   Цена за шт: " << price << " руб." << endl;
        cout << "   Количество: " << quantity << " шт." << endl;
    }

    double calculateTotalCost() const override {
        return quantity * price;
    }

    string getType() const override { return "Альбом"; }

    void useItem(int amount = 1) override {
        if (amount > quantity) {
            cout << "Недостаточно альбомов на складе!" << endl;
            return;
        }
        quantity -= amount;
        cout << "Использовано " << amount << " альбомов. Осталось: " << quantity << endl;
    }
};

// Класс Карандаши
class Pencil : public StationeryItem {
private:
    string hardness;
    string color;
    bool withEraser;

public:
    Pencil(const string& name, const string& brand, double price, int quantity,
        const string& hardness, const string& color, bool eraser = true)
        : StationeryItem(name, brand, price, quantity),
        hardness(hardness), color(color), withEraser(eraser) {
    }

    void displayInfo() const override {
        cout << "КАРАНДАШ: " << name << endl;
        cout << "   Бренд: " << brand << endl;
        cout << "   Твердость: " << hardness << endl;
        cout << "   Цвет: " << color << endl;
        cout << "   Ластик: " << (withEraser ? "есть" : "нет") << endl;
        cout << "   Цена за шт: " << price << " руб." << endl;
        cout << "   Количество: " << quantity << " шт." << endl;
    }

    double calculateTotalCost() const override {
        return quantity * price;
    }

    string getType() const override { return "Карандаш"; }

    void useItem(int amount = 1) override {
        if (amount > quantity) {
            cout << "Недостаточно карандашей на складе!" << endl;
            return;
        }
        quantity -= amount;
        cout << "Использовано " << amount << " карандашей. Осталось: " << quantity << endl;
    }
};

// Класс Ластики
class Eraser : public StationeryItem {
private:
    string material;
    string shape;
    string color;

public:
    Eraser(const string& name, const string& brand, double price, int quantity,
        const string& material, const string& shape, const string& color)
        : StationeryItem(name, brand, price, quantity),
        material(material), shape(shape), color(color) {
    }

    void displayInfo() const override {
        cout << "ЛАСТИК: " << name << endl;
        cout << "   Бренд: " << brand << endl;
        cout << "   Материал: " << material << endl;
        cout << "   Форма: " << shape << endl;
        cout << "   Цвет: " << color << endl;
        cout << "   Цена за шт: " << price << " руб." << endl;
        cout << "   Количество: " << quantity << " шт." << endl;
    }

    double calculateTotalCost() const override {
        return quantity * price;
    }

    string getType() const override { return "Ластик"; }

    void useItem(int amount = 1) override {
        if (amount > quantity) {
            cout << "Недостаточно ластиков на складе!" << endl;
            return;
        }
        quantity -= amount;
        cout << "Использовано " << amount << " ластиков. Осталось: " << quantity << endl;
    }
};

int main() {
    // Настройка русской кодировки
    setupRussianConsole();

    vector<unique_ptr<StationeryItem>> items;

    // Создание товаров
    items.push_back(make_unique<Pen>("Шариковая ручка", "Pilot", 50, 100,
        "синий", "0.7 мм", true));
    items.push_back(make_unique<Pen>("Гелевая ручка", "Pentel", 80, 75,
        "черный", "0.5 мм", false));

    items.push_back(make_unique<Notebook>("Тетрадь общая", "Hatber", 120, 200,
        96, "офсетная", "твердая", true));
    items.push_back(make_unique<Notebook>("Тетрадь для рисования", "Canson", 250, 50,
        48, "акварельная", "мягкая", false));

    items.push_back(make_unique<Album>("Альбом для рисования", "Канцлер", 300, 60,
        "А4", 40, "180 г/м²", true));
    items.push_back(make_unique<Album>("Скетчбук", "Moleskine", 1500, 20,
        "А5", 80, "120 г/м²", false));

    items.push_back(make_unique<Pencil>("Чернографитный карандаш", "Koh-i-Noor", 40, 150,
        "HB", "деревянный", true));
    items.push_back(make_unique<Pencil>("Цветной карандаш", "Faber-Castell", 60, 120,
        "мягкий", "красный", false));

    items.push_back(make_unique<Eraser>("Ластик белый", "Staedtler", 30, 200,
        "каучук", "прямоугольный", "белый"));
    items.push_back(make_unique<Eraser>("Ластик цветной", "Faber-Castell", 45, 100,
        "винил", "овальный", "синий"));

    cout << "=== ДЕМОНСТРАЦИЯ РАБОТЫ С МАГАЗИНОМ КАНЦЕЛЯРСКИХ ТОВАРОВ ===" << endl << endl;

    cout << "1. ИНФОРМАЦИЯ О ВСЕХ ТОВАРАХ:" << endl;
    cout << "=================================" << endl;
    for (const auto& item : items) {
        item->displayInfo();
        cout << endl;
    }

    cout << "2. РАСЧЕТ ОБЩЕЙ СТОИМОСТИ ТОВАРОВ ПО КАТЕГОРИЯМ:" << endl;
    cout << "=================================================" << endl;

    double totalStoreValue = 0;

    for (const auto& type : { "Ручка", "Тетрадь", "Альбом", "Карандаш", "Ластик" }) {
        cout << type << ":" << endl;
        double categoryTotal = 0;

        for (const auto& item : items) {
            if (item->getType() == type) {
                double itemTotal = item->calculateTotalCost();
                categoryTotal += itemTotal;
                cout << "   - " << item->getName() << ": " << itemTotal << " руб." << endl;
            }
        }

        cout << "   ИТОГО по категории: " << categoryTotal << " руб." << endl << endl;
        totalStoreValue += categoryTotal;
    }

    cout << "ОБЩАЯ СТОИМОСТЬ ВСЕХ ТОВАРОВ НА СКЛАДЕ: " << totalStoreValue << " руб." << endl << endl;

    cout << "3. ИСПОЛЬЗОВАНИЕ ТОВАРОВ (СПИСАНИЕ СО СКЛАДА):" << endl;
    cout << "==============================================" << endl;

    // Использование некоторых товаров
    items[0]->useItem(10);  // 10 ручек
    items[2]->useItem(25);  // 25 тетрадей
    items[6]->useItem(30);  // 30 карандашей
    cout << endl;

    cout << "4. ОБНОВЛЕННАЯ ИНФОРМАЦИЯ О ТОВАРАХ ПОСЛЕ СПИСАНИЯ:" << endl;
    cout << "====================================================" << endl;

    // Показываем обновленные данные для использованных товаров
    cout << "После списания со склада:" << endl;
    items[0]->displayInfo();
    cout << endl;
    items[2]->displayInfo();
    cout << endl;
    items[6]->displayInfo();
    cout << endl;

    cout << "5. ПОИСК ТОВАРОВ ПО БРЕНДАМ:" << endl;
    cout << "===============================" << endl;

    // Поиск товаров определенных брендов
    vector<string> brandsToFind = { "Pilot", "Faber-Castell", "Hatber" };

    for (const auto& brand : brandsToFind) {
        cout << "Бренд " << brand << ":" << endl;
        bool found = false;

        for (const auto& item : items) {
            if (item->getBrand() == brand) {
                cout << "   - " << item->getType() << ": " << item->getName()
                    << " (остаток: " << item->getQuantity() << " шт.)" << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "   Товары не найдены" << endl;
        }
        cout << endl;
    }

    return 0;
}