#include "phonebook.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

PhoneBook::PhoneBook(const std::string& file) : filename(file) {
    loadFromFile();
}

void PhoneBook::addContact(const Contact& contact) {
    contacts.push_back(contact);
    saveToFile();
}

void PhoneBook::removeContact(size_t index) {
    if (index < contacts.size()) {
        contacts.erase(contacts.begin() + index);
        saveToFile();
    }
}

void PhoneBook::editContact(size_t index, const Contact& newContact) {
    if (index < contacts.size()) {
        contacts[index] = newContact;
        saveToFile();
    }
}

std::vector<Contact> PhoneBook::searchByName(const std::string& name) const {
    std::vector<Contact> results;
    std::string lowerName = toLower(name);
    for (const auto& contact : contacts) {
        std::string fullName = contact.getLastName() + " " + contact.getFirstName() + " " + contact.getMiddleName();
        if (toLower(fullName).find(lowerName) != std::string::npos) {
            results.push_back(contact);
        }
    }
    return results;
}

void PhoneBook::sortByLastName() {
    std::sort(contacts.begin(), contacts.end(),
        [](const Contact& a, const Contact& b) {
            return a.getLastName() < b.getLastName();
        });
    saveToFile();
}

void PhoneBook::displayAll() const {
    for (size_t i = 0; i < contacts.size(); ++i) {
        std::cout << "[" << i << "]\n" << contacts[i].toString() << "\n\n";
    }
}

void PhoneBook::saveToFile() {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Ошибка сохранения файла\n";
        return;
    }
    for (const auto& contact : contacts) {
        file << contact.toFileString() << "\n";
    }
}

void PhoneBook::loadFromFile() {
    std::ifstream file(filename);
    if (!file) return; // Файла может не быть при первом запуске

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            try {
                contacts.push_back(Contact::fromFileString(line));
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка загрузки контакта.: " << e.what() << "\n";
            }
        }
    }
}

std::string PhoneBook::toLower(const std::string& str) const {
    std::string lowerStr = str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}