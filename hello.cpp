#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Contact {
    string name, phone, email;
};

class ContactManager {
private:
    vector<Contact> contacts;
    const string filename = "contacts.txt";

    void loadContacts() {
        ifstream fin(filename);
        Contact c;
        contacts.clear();
        while (fin >> ws && getline(fin, c.name) && getline(fin, c.phone) && getline(fin, c.email))
            contacts.push_back(c);
        fin.close();
    }

    void saveContacts() {
        ofstream fout(filename);
        for (auto &c : contacts)
            fout << c.name << "\n" << c.phone << "\n" << c.email << "\n";
        fout.close();
    }

public:
    ContactManager() { loadContacts(); }

    void addContact() {
        Contact c;
        cout << "\nEnter Name: ";
        getline(cin >> ws, c.name);
        cout << "Enter Phone: ";
        getline(cin, c.phone);
        cout << "Enter Email: ";
        getline(cin, c.email);
        contacts.push_back(c);
        saveContacts();
        cout << "\n✅ Contact added successfully!\n";
    }

    void displayContacts() {
        if (contacts.empty()) {
            cout << "\n⚠️ No contacts available!\n";
            return;
        }
        cout << "\n📒 Contact List:\n";
        cout << left << setw(20) << "Name" << setw(15) << "Phone" << "Email\n";
        cout << string(50, '-') << "\n";
        for (auto &c : contacts)
            cout << left << setw(20) << c.name << setw(15) << c.phone << c.email << "\n";
    }

    void searchContact() {
        string key;
        cout << "\n🔍 Enter name or phone to search: ";
        getline(cin >> ws, key);
        bool found = false;
        for (auto &c : contacts) {
            if (c.name == key || c.phone == key) {
                cout << "\nFound Contact:\n";
                cout << "Name: " << c.name << "\nPhone: " << c.phone << "\nEmail: " << c.email << "\n";
                found = true;
            }
        }
        if (!found) cout << "\n⚠️ Contact not found!\n";
    }

    void deleteContact() {
        string key;
        cout << "\n🗑️ Enter name of contact to delete: ";
        getline(cin >> ws, key);
        auto it = remove_if(contacts.begin(), contacts.end(),
                            [&](Contact &c) { return c.name == key; });
        if (it != contacts.end()) {
            contacts.erase(it, contacts.end());
            saveContacts();
            cout << "\n✅ Contact deleted successfully!\n";
        } else {
            cout << "\n⚠️ Contact not found!\n";
        }
    }

    void sortContacts() {
        sort(contacts.begin(), contacts.end(), [](Contact &a, Contact &b) {
            return a.name < b.name;
        });
        saveContacts();
        cout << "\n✅ Contacts sorted alphabetically!\n";
    }

    void editContact() {
        string key;
        cout << "\n✏️ Enter name of contact to edit: ";
        getline(cin >> ws, key);
        bool found = false;
        for (auto &c : contacts) {
            if (c.name == key) {
                found = true;
                cout << "\nEnter new phone: ";
                getline(cin, c.phone);
                cout << "Enter new email: ";
                getline(cin, c.email);
                saveContacts();
                cout << "\n✅ Contact updated successfully!\n";
                break;
            }
        }
        if (!found) cout << "\n⚠️ Contact not found!\n";
    }
};

int main() {
    ContactManager cm;
    int choice;

    do {
        cout << "\n========== SMART CONTACT MANAGER ==========\n";
        cout << "1. Add Contact\n";
        cout << "2. Display All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Edit Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Sort Contacts\n";
        cout << "0. Exit\n";
        cout << "==========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: cm.addContact(); break;
        case 2: cm.displayContacts(); break;
        case 3: cm.searchContact(); break;
        case 4: cm.editContact(); break;
        case 5: cm.deleteContact(); break;
        case 6: cm.sortContacts(); break;
        case 0: cout << "\n👋 Exiting... Goodbye!\n"; break;
        default: cout << "\n⚠️ Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
