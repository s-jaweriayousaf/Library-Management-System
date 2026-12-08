#include <iostream>
#include <string>
using namespace std;

const int MAX_BOOKS = 50;

struct Book
{
    int id;
    string title;
    int price;
    bool issued;  
};

Book books[MAX_BOOKS] = {
    { 101, "C++ Basics", 500, false },
    { 102, "Physics", 750, false },
    { 103, "Computer Programming", 860, true }
};
int totalBooks = 3;


int readNumber(string message)
{
    int number;
    while (true)
    {
        cout << message;
        cin >> number;
        if (cin.eof()) return 0;          
        if (!cin.fail() && number >= 0) break;
        cin.clear();                      
        cin.ignore(1000, '\n');         
        cout << "Invalid input. Try again.\n";
    }
    cin.ignore(1000, '\n');
    return number;
}


Book* findBook(int id)
{
    for (int i = 0; i < totalBooks; i++)
    {
        if (books[i].id == id) return &books[i];
    }
    return nullptr;
}

long long factorial(int n)
{
    long long result = 1;
    for (int i = 2; i <= n; i++)
    {
        result = result * i;
    }
    return result;
}

void showMenu()
{
    cout << "\n--- LIBRARY MENU ---\n";
    cout << "1. Search Book\n";
    cout << "2. Add Book\n";
    cout << "3. Issue Book\n";
    cout << "4. Return Book\n";
    cout << "5. Count Inventory\n";
    cout << "0. Exit\n";
}

void showBook(Book* b)
{
    cout << "ID: " << b->id
        << " | " << b->title
        << " | Rs " << b->price;

    if (b->issued)
        cout << " | Issued\n";
    else
        cout << " | Available\n";
}

void searchBook()
{
    Book* b = findBook(readNumber("Enter Book ID: "));

    if (b == nullptr)
        cout << "Book not found.\n";
    else
        showBook(b);
}

void addBook()
{
    if (totalBooks == MAX_BOOKS)
    {
        cout << "Library is full.\n";
        return;
    }

    int id = readNumber("New ID: ");
    if (findBook(id) != nullptr)
    {
        cout << "This ID already exists.\n";
        return;
    }

    books[totalBooks].id = id;
    cout << "Title: ";
    getline(cin, books[totalBooks].title);
    books[totalBooks].price = readNumber("Price (Rs): ");
    books[totalBooks].issued = false;
    totalBooks++;

    cout << "Book added.\n";
}

void issueBook()
{
    Book* b = findBook(readNumber("ID of book to issue: "));

    if (b == nullptr)
        cout << "Book not found.\n";
    else if (b->issued)
        cout << "Already issued.\n";
    else
    {
        b->issued = true;
        cout << "Book issued.\n";
    }
}

void returnBook()
{
    Book* b = findBook(readNumber("ID of book to return: "));

    if (b == nullptr)
    {
        cout << "Book not found.\n";
        return;
    }
    if (!b->issued)
    {
        cout << "This book was not issued.\n";
        return;
    }

    int days = readNumber("Days kept: ");
    int fine = 0;
    if (days > 14)
        fine = 150;
    else if (days > 7)
        fine = 50;

    b->issued = false;
    cout << "Book returned. Fine: Rs " << fine << endl;
}

void countInventory()
{
    int issued = 0;

    for (int i = 0; i < totalBooks; i++)
    {
        showBook(&books[i]);
        if (books[i].issued) issued++;
    }

    cout << "Total books: " << totalBooks << endl;
    cout << "Issued: " << issued << endl;
    cout << "Available: " << totalBooks - issued << endl;

    if (totalBooks <= 20)
        cout << "Ways to arrange the books: " << factorial(totalBooks) << endl;
}

int main()
{
    int choice;
    do
    {
        showMenu();
        choice = readNumber("Your choice: ");

        switch (choice)
        {
        case 1: searchBook();     break;
        case 2: addBook();        break;
        case 3: issueBook();      break;
        case 4: returnBook();     break;
        case 5: countInventory(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Wrong choice.\n";
        }
    } while (choice != 0);

    return 0;
}