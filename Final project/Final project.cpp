#include<iostream>
#include<string>
#include<fstream>  
using namespace std;

struct book {
    string title;
    string isbn;
    string author;
    string publisher;
    int copies;
    int edition;
};

book library[100];
int bookcount = 0;

void saveToFile() {
    ofstream file("books.txt");
    for (int i = 0; i < bookcount; i++) {
        file << library[i].title << endl;
        file << library[i].isbn << endl;
        file << library[i].author << endl;
        file << library[i].publisher << endl;
        file << library[i].copies << endl;
        file << library[i].edition << endl;
        file << "---" << endl;
    }
    file.close();
}

void loadFromFile() {
    ifstream file("books.txt");
    if (!file) return;

    while (!file.eof()) {
        string separator;

        getline(file, library[bookcount].title);
        if (library[bookcount].title == "") break;

        getline(file, library[bookcount].isbn);
        getline(file, library[bookcount].author);
        getline(file, library[bookcount].publisher);

        file >> library[bookcount].copies;
        file >> library[bookcount].edition;
        file.ignore();

        getline(file, separator);
        bookcount++;
    }

    file.close();
}

void addBook() {
    cout << "Enter the title of the book: ";
    cin.ignore();

    getline(cin, library[bookcount].title);

    cout << "Enter author name: ";
    getline(cin, library[bookcount].author);

    cout << "Enter publisher: ";
    getline(cin, library[bookcount].publisher);

    cout << "Enter ISBN number: ";
    cin >> library[bookcount].isbn;

    cout << "Enter number of copies: ";
    cin >> library[bookcount].copies;

    cout << "Enter edition year: ";
    cin >> library[bookcount].edition;

    bookcount++;
}

void deleteBook() {
    string isbn;
    cout << "enter the ISBN number" << endl;
    cin >> isbn;
    for (int i = 0; i < bookcount; i++) {
        if (library[i].isbn == isbn) {
            for (int j = i; j < bookcount - 1; j++) {
                library[j] = library[j + 1];
            }
            bookcount--;
            break;
        }
    }
}

void modifyBook() {
    string isbn;
    cout << "enter te IBN number you want to modify" << endl;
    cin >> isbn;
    bool isfound = false;
    for (int i = 0; i < bookcount; i++) {
        if (library[i].isbn == isbn) {
            isfound = true;
            cout << "current data" << endl;
            cout << library[i].title << endl;
            cout << library[i].author << endl;
            cout << library[i].isbn << endl;
            cout << library[i].edition << endl;
            cout << library[i].copies << endl;
            cout << library[i].publisher << endl;
            int choice;
            while (true) {
                cout << "enter the field you want ro update" << endl;
                cout << "1 title" << endl;
                cout << "2 author" << endl;
                cout << "3 isbn" << endl;
                cout << "4 edition" << endl;
                cout << "5 copies" << endl;
                cout << "6 publisher" << endl;
                cout << "0 exit" << endl;
                cin >> choice;
                switch (choice)
                {
                case 1: cout << "Enter new title: "; cin >> library[i].title; break;
                case 2: cout << "Enter new author: "; cin >> library[i].author; break;
                case 3: cout << "Enter new ISBN: "; cin >> library[i].isbn; break;
                case 4: cout << "Enter new edition: "; cin >> library[i].edition; break;
                case 5: cout << "Enter new copies: "; cin >> library[i].copies; break;
                case 6: cout << "Enter new publisher: "; cin >> library[i].publisher; break;
                case 0:return;
                default: cout << "Invalid choice!"; break;
                }
            }
        }
    }
    if (!isfound) {
        cout << "BOOK NOT FOUND" << endl;
    }
}

void searchBookByISBN() {
    string isbn;
    cout << "enter the Isbn of bok you want to search" << endl;
    cin >> isbn;
    bool found = false;
    for (int i = 0; i < bookcount; i++) {
        if (library[i].isbn == isbn) {
            found = true;
            cout << "BOOK FOUND" << endl;
            cout << "author " << library[i].author << endl;
            cout << "book title " << library[i].title << endl;
            cout << "book isbn " << library[i].isbn << endl;
            cout << "book edition " << library[i].edition << endl;
            cout << "book publisher " << library[i].publisher << endl;
            cout << "book copies " << library[i].copies << endl;
        }
    }
    if (!found) {
        cout << "book not found" << endl;
    }
}

void searchBookByTitle() {
    cin.ignore();
    string title;
    cout << "Enter title to search: ";
    getline(cin, title);

    bool found = false;
    for (int i = 0; i < bookcount; i++) {
        if (library[i].title == title) {
            found = true;
            cout << "BOOK FOUND:\n";
            cout << "Title: " << library[i].title << endl;
            cout << "Author: " << library[i].author << endl;
            cout << "Publisher: " << library[i].publisher << endl;
            cout << "ISBN: " << library[i].isbn << endl;
            cout << "Copies: " << library[i].copies << endl;
            cout << "Edition: " << library[i].edition << endl;
        }
    }

    if (!found) cout << "Book not found.\n";
}

void sortByTitle() {
    for (int i = 0; i < bookcount; i++) {
        for (int j = i + 1; j < bookcount; j++) {
            if (library[j].title < library[i].title) {
                book temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

void sortByEdition() {
    for (int i = 0; i < bookcount; i++) {
        for (int j = i + 1; j < bookcount; j++) {
            if (library[j].edition < library[i].edition) {
                book temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

void borrowBook() {
    string ISBN;
    cout << "enter the ISBN of book you want to borrow" << endl;
    cin >> ISBN;
    bool found = false;
    for (int i = 0; i < bookcount; i++) {
        if (library[i].isbn == ISBN) {
            found = true;
            if (library[i].copies > 0) {
                library[i].copies--;
                cout << "book borrowed successfully" << endl;
                cout << "remaining copies: " << library[i].copies << endl;
            }
        }
    }
    if (!found) {
        cout << "book not found" << endl;
    }
}

void returnBook() {
    string ISBN;
    cout << "enter the ISBN of book you want to return" << endl;
    cin >> ISBN;
    bool found = false;
    for (int i = 0; i < bookcount; i++) {
        if (library[i].isbn == ISBN) {
            found = true;
            library[i].copies++;
            cout << "book returned successfully" << endl;
            cout << "remaining copies: " << library[i].copies << endl;
        }
    }
    if (!found) {
        cout << "book not found" << endl;
    }
}

void displayBooks() {
    if (bookcount == 0) {
        cout << "No books available." << endl;
        return;
    }

    for (int i = 0; i < bookcount; i++) {
        cout << "book " << i + 1 << endl;
        cout << "Title: " << library[i].title << endl;
        cout << "ISBN: " << library[i].isbn << endl;
        cout << "Author: " << library[i].author << endl;
        cout << "Publisher: " << library[i].publisher << endl;
        cout << "Copies: " << library[i].copies << endl;
        cout << "Edition: " << library[i].edition << endl;
    }
}

int main() {

    loadFromFile();   // <-- loads books at start

    int choice;

    while (true) {

        cout << "1) add book" << endl;
        cout << "2) delete book" << endl;
        cout << "3) modify book information" << endl;
        cout << "4) search for a book by ISBN" << endl;
        cout << "5) search for a book by title" << endl;
        cout << "6) sort book by title" << endl;
        cout << "7) sort books with the same title by edition " << endl;
        cout << "8) view all available books" << endl;
        cout << "9) borrow book" << endl;
        cout << "10) return a book" << endl;
        cout << "0) exit" << endl;
        cin >> choice;

        switch (choice) {
        case 1: addBook(); break;
        case 2: deleteBook(); break;
        case 3: modifyBook(); break;
        case 4: searchBookByISBN(); break;
        case 5: searchBookByTitle(); break;
        case 6: sortByTitle(); break;
        case 7: sortByEdition(); break;
        case 8: displayBooks(); break;
        case 9: borrowBook(); break;
        case 10: returnBook(); break;

        case 0:
            saveToFile();    // <-- saves books before exiting
            return 0;

        default: cout << "Invalid choice!";
        }
    }
}


