#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <windows.h>
#include <limits>
using namespace std;

// ?? Color
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// ?? Clear Screen
void clearScreen() {
    system("cls");
}

// ? Wait
void waitForEnter() {
    cout << "\nPress ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ?? Title
void showTitle() {
    setColor(3);
    cout << "\n\n";
    cout << "       ========================================\n";
    cout << "           LIBRARY MANAGEMENT SYSTEM\n";
    cout << "              (DSA Project - C++)\n";
    cout << "       ========================================\n";
    setColor(7);
}

// ?? Book Structure
struct Book {
    int id;
    string name;
};

// ?? Display Available Books
void displayBooks(vector<Book>& books) {

    if (books.size() == 0) {
        cout << "No available books.\n";
        return;
    }

    cout << "\nAvailable Books:\n";
    for (int i = 0; i < books.size(); i++) {
        cout << books[i].id << " | " << books[i].name << endl;
    }
}

// ?? Search Book
void searchBook(vector<Book>& books) {

    int id;
    cout << "Enter Book ID: ";
    cin >> id;

    for (int i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            setColor(2);
            cout << "Found: " << books[i].name << endl;
            setColor(7);
            return;
        }
    }

    setColor(4);
    cout << "Book not found!\n";
    setColor(7);
}

// ? Add Book
void addBook(vector<Book>& books) {

    Book b;

    cout << "Enter Book ID: ";
    cin >> b.id;

    cout << "Enter Book Name: ";
    cin >> b.name;

    books.push_back(b);

    setColor(2);
    cout << "Book added successfully!\n";
    setColor(7);
}

// ?? Sort Books
void sortBooks(vector<Book>& books) {

    int n = books.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (books[j].id > books[j + 1].id) {

                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;

                displayBooks(books);
                Sleep(300);
            }
        }
    }

    cout << "Sorting completed!\n";
}

// ?? Issue Book (Queue)
void issueBook(vector<Book>& books, queue<Book>& issued) {

    int id;
    cout << "Enter Book ID to issue: ";
    cin >> id;

    for (int i = 0; i < books.size(); i++) {

        if (books[i].id == id) {

            issued.push(books[i]);

            setColor(6);
            cout << "Issued: " << books[i].name << endl;
            setColor(7);

            // Remove from available
            for (int j = i; j < books.size() - 1; j++) {
                books[j] = books[j + 1];
            }
            books.pop_back();

            return;
        }
    }

    setColor(4);
    cout << "Book not found!\n";
    setColor(7);
}

// ?? Return Book (Stack)
void returnBook(queue<Book>& issued, stack<Book>& returned) {

    if (issued.empty()) {
        cout << "No issued books!\n";
        return;
    }

    int id;
    cout << "Enter Book ID to return: ";
    cin >> id;

    queue<Book> temp;
    bool found = false;

    while (!issued.empty()) {

        Book b = issued.front();
        issued.pop();

        if (b.id == id && !found) {
            returned.push(b);

            setColor(2);
            cout << "Returned: " << b.name << endl;
            setColor(7);

            found = true;
        }
        else {
            temp.push(b);
        }
    }

    issued = temp;

    if (!found)
        cout << "Book not found in issued list!\n";
}

// ?? Display Issued Books
void displayIssued(queue<Book> issued) {

    if (issued.empty()) {
        cout << "No issued books.\n";
        return;
    }

    cout << "\nIssued Books:\n";
    while (!issued.empty()) {
        cout << issued.front().id << " | " << issued.front().name << endl;
        issued.pop();
    }
}

// ?? Display Returned Books
void displayReturned(stack<Book> returned) {

    if (returned.empty()) {
        cout << "No returned books.\n";
        return;
    }

    cout << "\nReturned Books (Recent First):\n";
    while (!returned.empty()) {
        cout << returned.top().id << " | " << returned.top().name << endl;
        returned.pop();
    }
}

// ?? MAIN
int main() {

    vector<Book> books;
    queue<Book> issued;
    stack<Book> returned;

    int choice;

    do {
        clearScreen();
        showTitle();

        cout << "\n========== MENU ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display Available Books\n";
        cout << "3. Sort Books\n";
        cout << "4. Search Book\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Display Issued Books\n";
        cout << "8. Display Returned Books\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addBook(books);
            waitForEnter();
            break;

        case 2:
            displayBooks(books);
            waitForEnter();
            break;

        case 3:
            sortBooks(books);
            waitForEnter();
            break;

        case 4:
            searchBook(books);
            waitForEnter();
            break;

        case 5:
            issueBook(books, issued);
            waitForEnter();
            break;

        case 6:
            returnBook(issued, returned);
            waitForEnter();
            break;

        case 7:
            displayIssued(issued);
            waitForEnter();
            break;

        case 8:
            displayReturned(returned);
            waitForEnter();
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
            waitForEnter();
        }

    } while (choice != 0);

    return 0;
}
