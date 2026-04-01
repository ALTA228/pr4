#include <iostream>
#include <string>
#include <algorithm>
#include <iomanip>
#include <windows.h>

using namespace std;

#pragma execution_character_set("utf-8")
// Структура з ЛР №3
struct Apartment {
    int id;
    string type;
    string amenities;
    int jek_number;
    string owner_surname;
    string address;
};

class BaseHousing {
protected:
    Apartment* data;
    int size;

public:
    BaseHousing(int s) : size(s) {
        data = new Apartment[size];
    }

    virtual ~BaseHousing() {
        delete[] data;
    }

    void input() {
        for (int i = 0; i < size; i++) {
            data[i].id = i + 1;
            cout << "\nЗапис #" << data[i].id << ":" << endl;
            cout << "Тип: "; cin >> data[i].type;
            cout << "Зручності: "; cin >> data[i].amenities;
            cout << "Номер ЖЕКу: "; cin >> data[i].jek_number;
            cout << "Прізвище власника: "; cin >> data[i].owner_surname;
            cout << "Вулиця: "; cin >> data[i].address;
        }
    }

    void display() const {
        cout << "\n" << left << setw(5) << "№" << setw(15) << "Власник" << setw(10) << "ЖЕК" << "Адреса" << endl;
        for (int i = 0; i < size; i++) {
            cout << left << setw(5) << data[i].id
                << setw(15) << data[i].owner_surname
                << setw(10) << data[i].jek_number
                << data[i].address << endl;
        }
    }
};

class SortedHousing : public BaseHousing {
public:
    SortedHousing(int s) : BaseHousing(s) {}

    void sortBySurname() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (data[j].owner_surname > data[j + 1].owner_surname) {
                    swap(data[j], data[j + 1]);
                }
            }
        }
        cout << "\n[Система]: Масив відсортовано за прізвищем у похідному класі." << endl;
    }

    void findJek5() {
        cout << "\nВласники квартир ЖЕКу №5:" << endl;
        for (int i = 0; i < size; i++) {
            if (data[i].jek_number == 5) {
                cout << "- " << data[i].owner_surname << endl;
            }
        }
    }
};

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int n;
    cout << "Введіть кількість квартир: ";
    cin >> n;
    SortedHousing myRegistry(n);
    myRegistry.input();
    myRegistry.sortBySurname();
    myRegistry.display();
    myRegistry.findJek5();
    return 0;
}