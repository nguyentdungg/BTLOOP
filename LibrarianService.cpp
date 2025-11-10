// LibrarianService.cpp
#include "LibrarianService.h"
#include "Menu.h"

void LibrarianService::run(Librarian* librarian, vector<Book>& books, DataManager& dataManager) {
    int choice = 0;
    while (choice!= 5) {
        Menu::displayLibrarianMenu(librarian->getName());
        choice = Menu::getIntegerInput();

        switch (choice) {
            case 1: addBook(books, dataManager); break;
            case 2: editBook(books); break;
            case 3: Menu::viewAllBooks(books); break;
            case 4: searchBook(books); break;
            case 5: cout << "Dang xuat..." << endl; break;
            default: cout << "Lua chon khong hop le. Vui long chon lai." << endl; break;
        }
        if (choice!= 5) Menu::pause();
    }
}

void LibrarianService::addBook(vector<Book>& books, DataManager& dataManager) {
    string title, author;
    int quantity;
    cout << "--- Them Sach Moi ---" << endl;
    cout << "Nhap tieu de sach: ";
    getline(cin >> ws, title);
    cout << "Nhap tac gia: ";
    getline(cin >> ws, author);
    cout << "Nhap so luong: ";
    quantity = Menu::getIntegerInput();

    int newId = dataManager.getNextBookId();
    books.push_back(Book(newId, title, author, quantity, quantity));
    cout << "Them sach moi thanh cong!" << endl;
}

void LibrarianService::editBook(vector<Book>& books) {
    Menu::viewAllBooks(books);
    cout << "--- Chinh Sua Thong Tin Sach ---" << endl;
    cout << "Nhap ID sach can chinh sua: ";
    int idToEdit = Menu::getIntegerInput();

    for (auto& book : books) {
        if (book.getId() == idToEdit) {
            string newTitle, newAuthor;
            int newTotal;
            cout << "Nhap tieu de moi (de trong de giu nguyen): ";
            getline(cin, newTitle); 
            cout << "Nhap tac gia moi (de trong de giu nguyen): ";
            getline(cin, newAuthor); 
            cout << "Nhap tong so luong moi (-1 de giu nguyen): ";
            newTotal = Menu::getIntegerInput();

            if (!newTitle.empty()) book.setTitle(newTitle);
            if (!newAuthor.empty()) book.setAuthor(newAuthor);

            if (newTotal != -1) {
                int borrowedCount = book.getTotalQuantity() - book.getAvailableQuantity();

                if (newTotal < borrowedCount) {
                    cout << "Loi: So luong moi (" << newTotal 
                         << ") nho hon so sach dang duoc muon (" << borrowedCount << ")." << endl;
                    cout << "Cap nhat so luong that bai." << endl;
                } else {
                    book.setTotalQuantity(newTotal);
                    book.setAvailableQuantity(newTotal - borrowedCount);
                    cout << "Cap nhat so luong thanh cong! (Tong: " << newTotal 
                         << ", Con lai: " << (newTotal - borrowedCount) << ")" << endl;
                }
            }
            cout << "Cap nhat thong tin sach thanh cong!" << endl;
            return;
        }
    }
    cout << "Khong tim thay sach voi ID " << idToEdit << "." << endl;
}

void LibrarianService::searchBook(const vector<Book>& books) {
    Menu::searchAndDisplayBooks(books);
}