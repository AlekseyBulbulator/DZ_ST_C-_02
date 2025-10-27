#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

class Abonent {
private:
    char* fullName;
    char homePhone[16];
    char workPhone[16];
    char mobilePhone[16];
    char extraInfo[101];

    void safeCopy(char* dest, const char* src, size_t destSize) {
        if (src) {
            strncpy(dest, src, destSize - 1);
            dest[destSize - 1] = '\0';
        }
        else {
            dest[0] = '\0';
        }
    }

public:
    Abonent() : fullName(nullptr) {
        homePhone[0] = '\0';
        workPhone[0] = '\0';
        mobilePhone[0] = '\0';
        extraInfo[0] = '\0';
    }

    Abonent(const char* name, const char* home, const char* work,
        const char* mobile, const char* extra) : fullName(nullptr) {
        setFullName(name);
        setHomePhone(home);
        setWorkPhone(work);
        setMobilePhone(mobile);
        setExtraInfo(extra);
    }

    Abonent(const Abonent& other) : fullName(nullptr) {
        setFullName(other.fullName);
        setHomePhone(other.homePhone);
        setWorkPhone(other.workPhone);
        setMobilePhone(other.mobilePhone);
        setExtraInfo(other.extraInfo);
    }

    ~Abonent() {
        delete[] fullName;
    }

    Abonent& operator=(const Abonent& other) {
        if (this != &other) {
            setFullName(other.fullName);
            setHomePhone(other.homePhone);
            setWorkPhone(other.workPhone);
            setMobilePhone(other.mobilePhone);
            setExtraInfo(other.extraInfo);
        }
        return *this;
    }

    inline const char* getFullName() const { return fullName ? fullName : ""; }
    inline const char* getHomePhone() const { return homePhone; }
    inline const char* getWorkPhone() const { return workPhone; }
    inline const char* getMobilePhone() const { return mobilePhone; }
    inline const char* getExtraInfo() const { return extraInfo; }

    void setFullName(const char* name) {
        delete[] fullName;
        if (name && name[0] != '\0') {
            fullName = new char[strlen(name) + 1];
            safeCopy(fullName, name, strlen(name) + 1);
        }
        else {
            fullName = new char[1];
            fullName[0] = '\0';
        }
    }

    void setHomePhone(const char* phone) {
        safeCopy(homePhone, phone, sizeof(homePhone));
    }

    void setWorkPhone(const char* phone) {
        safeCopy(workPhone, phone, sizeof(workPhone));
    }

    void setMobilePhone(const char* phone) {
        safeCopy(mobilePhone, phone, sizeof(mobilePhone));
    }

    void setExtraInfo(const char* info) {
        safeCopy(extraInfo, info, sizeof(extraInfo));
    }

    void display() const {
        cout << "ФИО: " << getFullName() << endl;
        cout << "Домашний телефон: " << homePhone << endl;
        cout << "Рабочий телефон: " << workPhone << endl;
        cout << "Мобильный телефон: " << mobilePhone << endl;
        cout << "Доп. информация: " << extraInfo << endl;
        cout << "------------------------" << endl;
    }

    void saveToFile(ofstream& file) const {
        file << getFullName() << endl;
        file << homePhone << endl;
        file << workPhone << endl;
        file << mobilePhone << endl;
        file << extraInfo << endl;
    }

    void loadFromFile(ifstream& file) {
        char buffer[256];

        file.getline(buffer, sizeof(buffer));
        setFullName(buffer);

        file.getline(homePhone, sizeof(homePhone));
        file.getline(workPhone, sizeof(workPhone));
        file.getline(mobilePhone, sizeof(mobilePhone));
        file.getline(extraInfo, sizeof(extraInfo));
    }
};

class PhoneBook {
private:
    Abonent** abonents;
    int capacity;
    int size;

    void resize() {
        capacity = capacity == 0 ? 2 : capacity * 2;
        Abonent** newAbonents = new Abonent * [capacity];
        for (int i = 0; i < size; i++) {
            newAbonents[i] = abonents[i];
        }
        delete[] abonents;
        abonents = newAbonents;
    }

public:
    PhoneBook() : capacity(0), size(0), abonents(nullptr) {
        resize();
    }

    PhoneBook(const PhoneBook& other) : capacity(0), size(0), abonents(nullptr) {
        for (int i = 0; i < other.size; i++) {
            addAbonent(other.abonents[i]->getFullName(),
                other.abonents[i]->getHomePhone(),
                other.abonents[i]->getWorkPhone(),
                other.abonents[i]->getMobilePhone(),
                other.abonents[i]->getExtraInfo());
        }
    }

    ~PhoneBook() {
        clear();
        delete[] abonents;
    }

    PhoneBook& operator=(const PhoneBook& other) {
        if (this != &other) {
            clear();
            for (int i = 0; i < other.size; i++) {
                addAbonent(other.abonents[i]->getFullName(),
                    other.abonents[i]->getHomePhone(),
                    other.abonents[i]->getWorkPhone(),
                    other.abonents[i]->getMobilePhone(),
                    other.abonents[i]->getExtraInfo());
            }
        }
        return *this;
    }

    void addAbonent(const char* name, const char* home, const char* work,
        const char* mobile, const char* extra) {
        if (size == capacity) {
            resize();
        }
        abonents[size++] = new Abonent(name, home, work, mobile, extra);
    }

    bool removeAbonent(const char* name) {
        for (int i = 0; i < size; i++) {
            if (strcmp(abonents[i]->getFullName(), name) == 0) {
                delete abonents[i];
                for (int j = i; j < size - 1; j++) {
                    abonents[j] = abonents[j + 1];
                }
                size--;
                return true;
            }
        }
        return false;
    }

    Abonent* findAbonent(const char* name) const {
        for (int i = 0; i < size; i++) {
            if (strcmp(abonents[i]->getFullName(), name) == 0) {
                return abonents[i];
            }
        }
        return nullptr;
    }

    void showAll() const {
        if (size == 0) {
            cout << "Телефонная книга пуста!" << endl;
            return;
        }
        for (int i = 0; i < size; i++) {
            cout << i + 1 << ". ";
            abonents[i]->display();
        }
    }

    void clear() {
        for (int i = 0; i < size; i++) {
            delete abonents[i];
        }
        size = 0;
    }

    int getSize() const { return size; }

    void saveToFile(const char* filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Ошибка открытия файла для записи!" << endl;
            return;
        }

        file << size << endl;
        for (int i = 0; i < size; i++) {
            abonents[i]->saveToFile(file);
        }
        file.close();
        cout << "Данные сохранены в файл: " << filename << " (записей: " << size << ")" << endl;
    }

    void loadFromFile(const char* filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Ошибка открытия файла для чтения!" << endl;
            return;
        }

        clear();

        int fileSize;
        file >> fileSize;
        file.ignore();

        for (int i = 0; i < fileSize; i++) {
            if (size == capacity) {
                resize();
            }
            abonents[size] = new Abonent();
            abonents[size]->loadFromFile(file);
            size++;
        }
        file.close();
        cout << "Данные загружены из файла: " << filename << " (записей: " << size << ")" << endl;
    }
};

void showMenu() {
    cout << "\n=== ТЕЛЕФОННАЯ КНИГА ===" << endl;
    cout << "1. Добавить абонента" << endl;
    cout << "2. Удалить абонента" << endl;
    cout << "3. Найти абонента" << endl;
    cout << "4. Показать всех абонентов" << endl;
    cout << "5. Сохранить в файл" << endl;
    cout << "6. Загрузить из файла" << endl;
    cout << "7. Очистить телефонную книгу" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "RU");

    PhoneBook phoneBook;
    int choice;
    char name[100], home[16], work[16], mobile[16], extra[101], filename[100];

    do {
        showMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            cout << "Введите ФИО: ";
            cin.getline(name, sizeof(name));
            cout << "Введите домашний телефон: ";
            cin.getline(home, sizeof(home));
            cout << "Введите рабочий телефон: ";
            cin.getline(work, sizeof(work));
            cout << "Введите мобильный телефон: ";
            cin.getline(mobile, sizeof(mobile));
            cout << "Введите дополнительную информацию: ";
            cin.getline(extra, sizeof(extra));
            phoneBook.addAbonent(name, home, work, mobile, extra);
            cout << "Абонент добавлен!" << endl;
            break;
        }

        case 2: {
            if (phoneBook.getSize() == 0) {
                cout << "Телефонная книга пуста!" << endl;
                break;
            }
            cout << "Введите ФИО для удаления: ";
            cin.getline(name, sizeof(name));
            if (phoneBook.removeAbonent(name)) {
                cout << "Абонент удален!" << endl;
            }
            else {
                cout << "Абонент не найден!" << endl;
            }
            break;
        }

        case 3: {
            if (phoneBook.getSize() == 0) {
                cout << "Телефонная книга пуста!" << endl;
                break;
            }
            cout << "Введите ФИО для поиска: ";
            cin.getline(name, sizeof(name));
            Abonent* found = phoneBook.findAbonent(name);
            if (found) {
                cout << "Найден абонент:" << endl;
                found->display();
            }
            else {
                cout << "Абонент не найден!" << endl;
            }
            break;
        }

        case 4:
            phoneBook.showAll();
            break;

        case 5: {
            cout << "Введите имя файла для сохранения: ";
            cin.getline(filename, sizeof(filename));
            phoneBook.saveToFile(filename);
            break;
        }

        case 6: {
            cout << "Введите имя файла для загрузки: ";
            cin.getline(filename, sizeof(filename));
            phoneBook.loadFromFile(filename);
            break;
        }

        case 7:
            phoneBook.clear();
            cout << "Телефонная книга очищена!" << endl;
            break;

        case 0:
            cout << "Выход из программы..." << endl;
            break;

        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);

    return 0;
}