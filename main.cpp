#include <iostream>
#include <string>
using namespace std;

const int MAX_BOOKS = 50;

enum Status { AVAILABLE, ISSUED };
struct Book
{
    int id;
    string title;
    int price;
    Status status;
};


Book books[MAX_BOOKS] =
{
    { 101, "C++ Basics", 500,AVAILABLE },
    { 102, "The Physics", 750, AVAILABLE },
    { 103, "Maths Problems", 860, ISSUED},
    { 104, "Urdu", 450, ISSUED },
    { 105, "Kite Runner", 850, ISSUED },
    { 106, "Great Expectations", 700, ISSUED },
    { 107, "Little Red Riding Hood", 900, AVAILABLE },
    { 108, "Oliver Twist", 860, ISSUED },
    { 111, "Islamic Studies", 550, ISSUED },
    { 112, "History", 1000, AVAILABLE },
    { 114, "Rapunzel", 1200, AVAILABLE },
    { 115, "Wings Of Fire", 750, AVAILABLE },
    { 116, "Ethics", 600, ISSUED },
    { 117, "The Little Prince", 450, AVAILABLE },
    { 118, "Oliver Twist", 890, AVAILABLE },
    { 119, "Application Of Physics", 1000, ISSUED },
    { 121, "Atomic Habits", 1500, AVAILABLE },
    { 123, "The Hobbit", 600, ISSUED },
    { 125, "Harry Potter", 1650, AVAILABLE },
    { 126, "Sherlock Holmes", 1000, ISSUED},
};
int totalBooks = 20;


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

// Show the menu
void showMenu()
{
    cout << "\n   LIBRARY MENU   \n";
    cout << "1. Search Book\n";
    cout << "2. Add Book\n";
    cout << "3. Issue Book\n";
    cout << "4. Return Book\n";
    cout << "5. Count Inventory\n";
    cout << "6. Search by Title\n";
    cout << "7. Update Price\n";
    cout << "8. Delete Book\n";
    cout << "9. Show Available Books\n";
    cout << "10. Show Total Value\n";
    cout << "0. Exit\n";
}

// Show the details of the book
void showBook(Book* b)
{
    cout << "ID: " << b->id
        << " | " << b->title
        << " | Rs " << b->price;

    if (b->status == ISSUED)
        cout << " | Issued\n";
    else
        cout << " | Available\n";
}


// Add a book to the library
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
    books[totalBooks].status = AVAILABLE;
    totalBooks++;

    cout << "Book added.\n";
}

// Issue a book
void issueBook(Book* b)
{

    if (b == nullptr)
        cout << "Book not found.\n";
    else if (b->status == ISSUED)
        cout << "Already issued.\n";
    else
    {
        b->status = ISSUED;
        cout << "Book issued.\n";
    }
}

// Return a book & calculate fine
void returnBook(Book* b)
{

    if (b == nullptr)
    {
        cout << "Book not found.\n";
        return;
    }
    if (b->status == AVAILABLE)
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

    b->status = AVAILABLE;
    cout << "Book returned. Fine: Rs " << fine << endl;
}

// Search a book by its ID
void searchBook()
{
    if (totalBooks == 0)
    {
        cout << "There are no books.\n";
        return;
    }

    cout << "\n--- BOOK LIST ---\n";
    for (int i = 0; i < totalBooks; i++)
    {
        showBook(&books[i]);
    }

    Book* b = findBook(readNumber("Enter book code (ID): "));
    if (b == nullptr)
    {
        cout << "Book not found.\n";
        return;
    }

    int option;
    do
    {
        cout << "\nSelected book:\n";
        showBook(b);
        cout << "1. Issue this book\n";
        cout << "2. Return this book\n";
        cout << "0. Back to main menu\n";
        option = readNumber("Your choice: ");

        if (option == 1)
            issueBook(b);
        else if (option == 2)
            returnBook(b);
        else if (option != 0)
            cout << "Wrong choice.\n";
    } while (option != 0);
}

// Count the number of books & tells how many are AVAILABLE & ISSUED
void countInventory()
{
    int issued = 0;
    int available = 0;

    for (int i = 0; i < totalBooks; i++)
    {
        showBook(&books[i]);
        if (books[i].status == ISSUED) issued++;
    }

    cout << "Total books: " << totalBooks << endl;
    cout << "Issued: " << issued << endl;
    cout << "Available: " << totalBooks - issued << endl;

    if (totalBooks <= 20)
        cout << "Ways to arrange the books: " << factorial(totalBooks) << endl;
}

// Search a book by its title
void searchByTitle()
{
    string title;
    cout << "Enter title: ";
    getline(cin, title);

    for (int i = 0; i < totalBooks; i++)
    {
        if (books[i].title == title)
        {
            showBook(&books[i]);
            return;
        }
    }
    cout << "Book not found.\n";
}

// Change the price of a book
void updatePrice()
{
    Book* b = findBook(readNumber("ID of book to update: "));

    if (b == nullptr)
    {
        cout << "Book not found.\n";
        return;
    }

    b->price = readNumber("New price (Rs): ");
    cout << "Price updated.\n";
}

// Remove a book 
void deleteBook()
{
    int id = readNumber("ID of book to delete: ");
    Book* b = findBook(id);

    if (b == nullptr)
    {
        cout << "Book not found.\n";
        return;
    }
    if (b->status == ISSUED)
    {
        cout << "Return the book before deleting it.\n";
        return;
    }

    Book* last = &books[totalBooks - 1];
    while (b < last)
    {
        *b = *(b + 1);
        b++;
    }
    totalBooks--;
    cout << "Book deleted.\n";
}

// Show Available Books
void showAvailable()
{
    int count = 0;

    for (int i = 0; i < totalBooks; i++)
    {
        if (books[i].status == AVAILABLE)
        {
            showBook(&books[i]);
            count++;
        }
    }

    if (count == 0)
        cout << "No books are available.\n";
}

// Add up the prices of all books
void showTotalValue()
{
    int total = 0;

    for (int i = 0; i < totalBooks; i++)
    {
        total = total + books[i].price;
    }

    cout << "Total value of books: Rs " << total << endl;
}

//Show menu
int main()
{
    int choice;
    do
    {
        showMenu();
        choice = readNumber("Your choice: ");

        switch (choice)
        {
        case 1: searchBook(); break;
        case 2: addBook(); break;
        case 3: issueBook(findBook(readNumber("ID of book to issue: "))); break;
        case 4: returnBook(findBook(readNumber("ID of book to return: "))); break;
        case 5: countInventory(); break;
        case 6: searchByTitle(); break;
        case 7: updatePrice(); break;
        case 8: deleteBook(); break;
        case 9: showAvailable(); break;
        case 10: showTotalValue(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Wrong choice.\n";
        }

        if (choice != 0)
        {
            cout << "\nPress Enter to continue...";
            cin.get();
            cout << "\n\n";
        }

    } while (choice != 0);
    return 0;
}
