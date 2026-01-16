#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include "contact.h"
#include <vector>
#include <string>

class PhoneBook {
private:
    std::vector<Contact> contacts;
    std::string filename;

    void saveToFile();
    void loadFromFile();
    std::string toLower(const std::string& str) const;

public:
    PhoneBook(const std::string& file = "phonebook.txt");

    void addContact(const Contact& contact);
    void removeContact(size_t index);
    void editContact(size_t index, const Contact& newContact);
    std::vector<Contact> searchByName(const std::string& name) const;
    void sortByLastName();
    void displayAll() const;
};

#endif // PHONEBOOK_H