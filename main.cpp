#include <iostream>
#include "phonebook.h"
#include <windows.h>

void displayMenu() {
    setlocale(LC_ALL, "rus");
    std::cout << "\n=== Телефонная книга ===\n";
    std::cout << "1. Добавить контакт\n";
    std::cout << "2. Посмотреть все контакты\n";
    std::cout << "3. Поиск контакта\n";
    std::cout << "4. Удалить контакт\n";
    std::cout << "5. Сортировать по фамилии\n";
    std::cout << "6. Выход\n";
    std::cout << "Выбор опции: ";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
    PhoneBook phoneBook;
    int choice = 0;

    while (true) {
        displayMenu();
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case 1: {
            std::string fn, ln, em, phone;
            std::cout << "Введите имя: ";
            std::getline(std::cin, fn);
            std::cout << "Введите фамилию: ";
            std::getline(std::cin, ln);
            std::cout << "Введите Email: ";
            std::getline(std::cin, em);
            std::cout << "Введите телефон: ";
            std::getline(std::cin, phone);

            try {
                Contact contact(fn, ln, em, phone);

                std::string middle, address, birth;
                std::cout << "Введите отчество (необязательно): ";
                std::getline(std::cin, middle);
                if (!middle.empty()) contact.setMiddleName(middle);

                std::cout << "Введите адресс (необязательно): ";
                std::getline(std::cin, address);
                contact.setAddress(address);

                std::cout << "Введите дату рождения (ДД.ММ.ГГГГ, необязательно): ";
                std::getline(std::cin, birth);
                if (!birth.empty()) contact.setBirthDate(birth);

                phoneBook.addContact(contact);
                std::cout << "Контакт успешно добавлен.\n";
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка: " << e.what() << "\n";
            }
            break;
        }
        case 2:
            phoneBook.displayAll();
            break;
        case 3: {
            std::string name;
            std::cout << "Введите имя для поиска: ";
            std::getline(std::cin, name);
            auto results = phoneBook.searchByName(name);
            if (results.empty()) {
                std::cout << "Контакты не найдены.\n";
            }
            else {
                for (const auto& contact : results) {
                    std::cout << contact.toString() << "\n\n";
                }
            }
            break;
        }
        case 4: {
            phoneBook.displayAll();
            std::cout << "Введите индекс для удаления: ";
            size_t index;
            std::cin >> index;
            phoneBook.removeContact(index);
            std::cout << "Контакт удален.\n";
            break;
        }
        case 5:
            phoneBook.sortByLastName();
            std::cout << "Отсортировано по фамилии.\n";
            break;
        case 6:
            std::cout << "Пока!\n";
            return 0;
        default:
            std::cout << "Неверный вариант.\n";
        }
    }

    return 0;
}