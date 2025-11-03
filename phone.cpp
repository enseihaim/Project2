#include <iostream>
#include <fstream>
#include <cstring>
#include<Windows.h>

using namespace std;

class Contact {
private:
   char* fullName;
   char homePhone[20];
   char workPhone[20];
   char mobilePhone[20];
   char additionalInfo[100];

public:
   Contact() : fullName(nullptr) {
       homePhone[0] = '\0';
       workPhone[0] = '\0';
       mobilePhone[0] = '\0';
       additionalInfo[0] = '\0';
   }

   Contact(const char* name, const char* home, const char* work, const char* mobile, const char* info) {
       fullName = new char[strlen(name) + 1];
       strcpy_s(fullName, strlen(name) + 1, name);
       strcpy_s(homePhone, home);
       strcpy_s(workPhone, work);
       strcpy_s(mobilePhone, mobile);
       strcpy_s(additionalInfo, info);
   }

   ~Contact() {
       delete[] fullName;
   }

   void setData(const char* name, const char* home, const char* work, const char* mobile, const char* info) {
       delete[] fullName;
       fullName = new char[strlen(name) + 1];
       strcpy_s(fullName, strlen(name) + 1, name);
       strcpy_s(homePhone, home);
       strcpy_s(workPhone, work);
       strcpy_s(mobilePhone, mobile);
       strcpy_s(additionalInfo, info);
   }

   const char* getName() const {
       return fullName;
   }

   const char* getHome() const {
       return homePhone;
   }

   const char* getWork() const {
       return workPhone;
   }

   const char* getMobile() const {
       return mobilePhone;
   }

   const char* getInfo() const {
       return additionalInfo;
   }

   void display() const {
       cout << "ПІБ: " << fullName << endl;
       cout << "Домашній: " << homePhone << endl;
       cout << "Робочий: " << workPhone << endl;
       cout << "Мобільний: " << mobilePhone << endl;
       cout << "Додатково: " << additionalInfo << endl;
       cout << "-------------------" << endl;
   }
};

class PhoneBook {
private:
   Contact* contacts;
   int count;
   int capacity;

public:
   PhoneBook() : count(0), capacity(10) {
       contacts = new Contact[capacity];
   }

   ~PhoneBook() {
       delete[] contacts;
   }

   void addContact() {
       char name[100], home[20], work[20], mobile[20], info[100];
       cout << "ПІБ: ";
       cin.ignore();
       cin.getline(name, 100);
       cout << "Домашній телефон: ";
       cin.getline(home, 20);
       cout << "Робочий телефон: ";
       cin.getline(work, 20);
       cout << "Мобільний телефон: ";
       cin.getline(mobile, 20);
       cout << "Додаткова інформація: ";
       cin.getline(info, 100);

       contacts[count].setData(name, home, work, mobile, info);
       count++;
   }

   void deleteContact() {
       char name[100];
       cout << "Введіть ПІБ для видалення: ";
       cin.ignore();
       cin.getline(name, 100);

       for (int i = 0; i < count; i++) {
           if (strcmp(contacts[i].getName(), name) == 0) {
               for (int j = i; j < count - 1; j++) {
                   contacts[j] = contacts[j + 1];
               }
               count--;
               return;
           }
       }
   }

   void searchContact() {
       char name[100];
       cout << "Введіть ПІБ для пошуку: ";
       cin.ignore();
       cin.getline(name, 100);

       for (int i = 0; i < count; i++) {
           if (strstr(contacts[i].getName(), name)) {
               contacts[i].display();
           }
       }
   }

   void showAll() {
       for (int i = 0; i < count; i++) {
           contacts[i].display();
       }
   }

   void saveToFile() {
       ofstream file("phonebook.txt");
       file << count << endl;
       for (int i = 0; i < count; i++) {
           file << contacts[i].getName() << endl;
           file << contacts[i].getHome() << endl;
           file << contacts[i].getWork() << endl;
           file << contacts[i].getMobile() << endl;
           file << contacts[i].getInfo() << endl;
       }
       file.close();
   }

   void loadFromFile() {
       ifstream file("phonebook.txt");
       file >> count;
       file.ignore();

       for (int i = 0; i < count; i++) {
           char name[100], home[20], work[20], mobile[20], info[100];
           file.getline(name, 100);
           file.getline(home, 20);
           file.getline(work, 20);
           file.getline(mobile, 20);
           file.getline(info, 100);
           contacts[i].setData(name, home, work, mobile, info);
       }
       file.close();
   }
};

int main() {
   SetConsoleCP(1251);
   SetConsoleOutputCP(1251);
   PhoneBook book;
   int choice;

   while (true) {
       cout << "\n1. Додати контакт" << endl;
       cout << "2. Видалити контакт" << endl;
       cout << "3. Шукати контакт" << endl;
       cout << "4. Показати всі контакти" << endl;
       cout << "5. Зберегти у файл" << endl;
       cout << "6. Завантажити з файлу" << endl;
       cout << "0. Вихід" << endl;
       cout << "Ваш вибір: ";
       cin >> choice;

       if (choice == 0) break;

       switch (choice) {
       case 1: book.addContact(); break;
       case 2: book.deleteContact(); break;
       case 3: book.searchContact(); break;
       case 4: book.showAll(); break;
       case 5: book.saveToFile(); break;
       case 6: book.loadFromFile(); break;
       }
   }
}