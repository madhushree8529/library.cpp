#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Book {
public:
    int bookID;
    char title[50];
    char author[50];
    bool isIssued;
    int issueDate;

    void addBook() {
        cout << "\nEnter Book ID: ";
        cin >> bookID;
        cin.ignore();

        cout << "Enter Title: ";
        cin.getline(title, 50);

        cout << "Enter Author: ";
        cin.getline(author, 50);

        isIssued = false;
        issueDate = 0;
    }

    void displayBook() {
        cout << "\nID: " << bookID;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (isIssued ? "Issued" : "Available") << endl;
    }
};

// Function to add book
void addBookToFile() {
    Book b;
    ofstream file("library.dat", ios::binary | ios::app);
    b.addBook();
    file.write((char*)&b, sizeof(b));
    file.close();
    cout << "\nBook Added Successfully!\n";
}

// Display all books
void displayBooks() {
    Book b;
    ifstream file("library.dat", ios::binary);

    while (file.read((char*)&b, sizeof(b))) {
        b.displayBook();
        cout << "-------------------\n";
    }

    file.close();
}

// Issue Book
void issueBook() {
    int id, today;
    cout << "\nEnter Book ID to issue: ";
    cin >> id;

    cout << "Enter today's date (number): ";
    cin >> today;

    Book b;
    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.bookID == id && !b.isIssued) {
            b.isIssued = true;
            b.issueDate = today;

            file.seekp(-sizeof(b), ios::cur);
            file.write((char*)&b, sizeof(b));

            cout << "\nBook Issued Successfully!\n";
            file.close();
            return;
        }
    }

    cout << "\nBook not available!\n";
    file.close();
}

// Return Book with Fine
void returnBook() {
    int id, returnDate;
    cout << "\nEnter Book ID to return: ";
    cin >> id;

    cout << "Enter return date: ";
    cin >> returnDate;

    Book b;
    fstream file("library.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.bookID == id && b.isIssued) {

            int daysLate = returnDate - b.issueDate;
            int fine = 0;

            if (daysLate > 7) {
                fine = (daysLate - 7) * 2; // ?2 per day
            }

            b.isIssued = false;
            b.issueDate = 0;

            file.seekp(-sizeof(b), ios::cur);
            file.write((char*)&b, sizeof(b));

            cout << "\nBook Returned Successfully!\n";
            cout << "Fine: ?" << fine << endl;

            file.close();
            return;
        }
    }

    cout << "\nInvalid Book ID!\n";
    file.close();
}

// Main Menu
int main() {
    int choice;

    do {
        cout << "\n====== DIGITAL LIBRARY SYSTEM ======\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBookToFile(); break;
            case 2: displayBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: cout << "\nThank you!\n"; break;
            default: cout << "\nInvalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
