// Contact Management System - file-based console application in C++
// Features: add, view (sorted by name), search (partial), delete (with confirmation),
// validation, persistent storage in contacts.txt using fstream.
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cctype>
using namespace std;

const string FILE_NAME = "contacts.txt";

struct Contact {
    string name;
    string phone;
    string email;
};

vector<Contact> contacts;

// ---------- helpers ----------
string toLower(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// reads a line; returns false on end of input
bool ask(const string &prompt, string &out) {
    cout << prompt;
    if (!getline(cin, out)) return false;
    out = trim(out);
    return true;
}

bool isValidPhone(const string &p) {
    if (p.size() != 10) return false;
    for (char c : p)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

bool phoneExists(const string &p) {
    for (const Contact &c : contacts)
        if (c.phone == p) return true;
    return false;
}

// ---------- file handling ----------
void saveContacts() {
    ofstream out(FILE_NAME);
    for (const Contact &c : contacts)
        out << c.name << "|" << c.phone << "|" << c.email << "\n";
}

void loadContacts() {
    ifstream in(FILE_NAME);
    string line;
    while (in && getline(in, line)) {
        if (trim(line).empty()) continue;
        stringstream ss(line);
        Contact c;
        getline(ss, c.name, '|');
        getline(ss, c.phone, '|');
        getline(ss, c.email, '|');
        contacts.push_back(c);
    }
}

// ---------- features ----------
void addContact() {
    Contact c;
    if (!ask("Name: ", c.name)) return;
    if (c.name.empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }
    if (c.name.find('|') != string::npos) {
        cout << "Name cannot contain the '|' character.\n";
        return;
    }
    if (!ask("Phone (10 digits): ", c.phone)) return;
    if (!isValidPhone(c.phone)) {
        cout << "Invalid phone. It must be exactly 10 digits.\n";
        return;
    }
    if (phoneExists(c.phone)) {
        cout << "This phone number is already saved.\n";
        return;
    }
    if (!ask("Email (optional, press Enter to skip): ", c.email)) return;
    if (c.email.find('|') != string::npos) {
        cout << "Email cannot contain the '|' character.\n";
        return;
    }
    contacts.push_back(c);
    saveContacts();
    cout << "Contact added: " << c.name << "\n";
}

void printTable(const vector<Contact> &list) {
    cout << left << setw(4) << "No." << setw(22) << "Name" << setw(13) << "Phone" << "Email\n";
    cout << string(60, '-') << "\n";
    int i = 1;
    for (const Contact &c : list)
        cout << left << setw(4) << i++ << setw(22) << c.name << setw(13) << c.phone
             << (c.email.empty() ? "-" : c.email) << "\n";
}

void viewContacts() {
    if (contacts.empty()) {
        cout << "No contacts saved.\n";
        return;
    }
    vector<Contact> sorted = contacts;
    sort(sorted.begin(), sorted.end(), [](const Contact &a, const Contact &b) {
        return toLower(a.name) < toLower(b.name);
    });
    cout << "\n--- ALL CONTACTS (sorted by name) ---\n";
    printTable(sorted);
    cout << "Total: " << sorted.size() << "\n";
}

// indexes of contacts whose name or phone contains the text (case-insensitive)
vector<int> findMatches(const string &text) {
    vector<int> result;
    string t = toLower(text);
    for (size_t i = 0; i < contacts.size(); i++)
        if (toLower(contacts[i].name).find(t) != string::npos ||
            contacts[i].phone.find(t) != string::npos)
            result.push_back((int)i);
    return result;
}

void searchContacts() {
    string text;
    if (!ask("Search by name or phone (partial allowed): ", text)) return;
    if (text.empty()) {
        cout << "Search text cannot be empty.\n";
        return;
    }
    vector<int> m = findMatches(text);
    if (m.empty()) {
        cout << "No contact found for '" << text << "'.\n";
        return;
    }
    vector<Contact> found;
    for (int i : m) found.push_back(contacts[i]);
    cout << "\n" << found.size() << " match(es) found:\n";
    printTable(found);
}

void deleteContact() {
    string text;
    if (!ask("Enter name or phone of the contact to delete (partial allowed): ", text)) return;
    if (text.empty()) {
        cout << "Search text cannot be empty.\n";
        return;
    }
    vector<int> m = findMatches(text);
    if (m.empty()) {
        cout << "No contact found for '" << text << "'.\n";
        return;
    }
    vector<Contact> found;
    for (int i : m) found.push_back(contacts[i]);
    printTable(found);

    string choice;
    if (!ask("Enter the No. of the contact to delete (0 to cancel): ", choice)) return;
    int n = 0;
    try { n = stoi(choice); } catch (...) { n = -1; }
    if (n == 0) {
        cout << "Delete cancelled.\n";
        return;
    }
    if (n < 1 || n > (int)m.size()) {
        cout << "Invalid number. Nothing deleted.\n";
        return;
    }
    int idx = m[n - 1];
    string confirm;
    if (!ask("Delete '" + contacts[idx].name + "' (" + contacts[idx].phone + ")? (y/n): ", confirm)) return;
    if (confirm == "y" || confirm == "Y") {
        string name = contacts[idx].name;
        contacts.erase(contacts.begin() + idx);
        saveContacts();
        cout << "Deleted: " << name << "\n";
    } else {
        cout << "Delete cancelled.\n";
    }
}

int main() {
    loadContacts();
    string input;
    while (true) {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add contact\n";
        cout << "2. View all contacts\n";
        cout << "3. Search contact\n";
        cout << "4. Delete contact\n";
        cout << "5. Exit\n";
        if (!ask("Enter choice: ", input)) break;
        if (input == "1") addContact();
        else if (input == "2") viewContacts();
        else if (input == "3") searchContacts();
        else if (input == "4") deleteContact();
        else if (input == "5") { cout << "Goodbye!\n"; break; }
        else cout << "Invalid choice. Enter 1-5.\n";
    }
    return 0;
}
