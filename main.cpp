#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

#define MAX_BOOKS 50
#define SQUARE(x) ((x) * (x))

enum Status { AVAILABLE, ISSUED };
enum Choice { EXIT, SEARCH, ADD, ISSUE, RETURN_BOOK, COUNT };

struct Book
{
    int id;
    string title;
    float price;
    Status status;
};

Book books[MAX_BOOKS];
int totalBooks = 0;

bool isFull();
int readInt(string msg);
Book* findBook(int id);
void showBook(const Book& b);
void loadSample();
void showMenu();
void searchBook();
void addBook();
void setStatus(Status* s, Status value);
void issueBook();
int calculateFine(int days);
void returnBook();
int countRecursive(int i);
long long factorial(int n);
void countInventory();

// ===== MAIN =====
int main()
{
    srand(static_cast<unsigned>(time(0)));
    loadSample();
    int choice;
    do {
        showMenu();
        choice = readInt("Your choice: ");
        switch (choice)
        {
        case SEARCH:      searchBook();     break;
        case ADD:         addBook();        break;
        case ISSUE:       issueBook();      break;
        case RETURN_BOOK: returnBook();     break;
        case COUNT:       countInventory(); break;
        case EXIT:        cout << "Goodbye!\n"; break;
        default:          cout << "Wrong choice.\n";
        }
    } while (choice != EXIT);
    return 0;
}

// ===== MENU =====
void showMenu() {
    cout << "\n LIBRARY MENU \n"
        << "1. Search Book\n2. Add Book\n3. Issue Book\n"
        << "4. Return Book\n5. Count Inventory\n0. Exit\n";
}


bool isFull() {
    return totalBooks >= MAX_BOOKS;
}

int readInt(string msg)
{
    int value;
    while (true) 
    {
        cout << msg;
        cin >> value;
        if (cin.eof()) exit(0);
        if (!cin.fail() && value >= 0) break;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please try again.\n";
    }
    cin.ignore(1000, '\n');
    return value;
}

Book* findBook(int id)
{
    for (int i = 0; i < totalBooks; i++) 
    {
        if (books[i].id == id) return &books[i];
    }
    return nullptr;
}

void showBook(const Book& b)
{
    cout << "ID: " << b.id << " | " << b.title << " | Rs " << b.price
        << " | " << (b.status == AVAILABLE ? "Available" : "Issued") << endl;
}

void loadSample() {
    books[0] = { 101, "C++ Basics", 500.5f, AVAILABLE };
    books[1] = { 102, "Physics", 750.0f, AVAILABLE };
    books[2] = { 103, "Computer Programming", 860.0f, ISSUED };
    totalBooks = 3;
}

// ===== SEARCH BOOK =====
void searchBook()
{
    int id = readInt("Enter Book ID: ");
    Book* ptr = findBook(id);
    if (ptr == nullptr)
    {
        cout << "Book not found.\n";
        return;
    }
    showBook(*ptr);
    Book** pp = &ptr;                      
    cout << "Title (via double pointer): " << (*pp)->title << endl;
}

// ===== ADD BOOK =====
void addBook() 
{
    try 
    {
        if (isFull()) throw "Library is full";
        int id = readInt("New ID: ");
        if (findBook(id) != nullptr) throw "This ID already exists";

        Book* temp = new Book;             
        temp->id = id;
        cout << "Title: ";
        getline(cin, temp->title);
        int rupees = readInt("Price (Rs): ");
        temp->price = static_cast<float>(rupees); 
        temp->status = AVAILABLE;

        books[totalBooks] = *temp;
        totalBooks++;

        delete temp;                      
        temp = nullptr;                  

        int code = rand() % 900 + 100;     
        cout << "Book added. Shelf code: " << code << endl;
        cout << "Random number (without range): " << rand() << endl;
    }
    catch (const char* msg)
    {
        cout << "Error: " << msg << endl;
    }
}

// ===== ISSUE BOOK =====
void setStatus(Status* s, Status value) 
{
    *s = value;                            
}

void issueBook()
{
    Book* ptr = findBook(readInt("ID of book to issue: "));
    if (ptr == nullptr) cout << "Book not found.\n";
    else if (ptr->status == ISSUED) cout << "Already issued.\n";
    else
    {
        setStatus(&ptr->status, ISSUED);
        cout << ptr->title << " has been issued.\n";
    }
}
int calculateFine(int days)
{
    if (days > 14) return 150;
    if (days > 7 && days <= 14) return 50;
    return 0;
}

// ===== RETURN BOOK =====
void returnBook()
{
    Book* ptr = findBook(readInt("ID of book to return: "));
    if (ptr == nullptr) { cout << "Book not found.\n"; return; }
    if (ptr->status == AVAILABLE) { cout << "This book was not issued.\n"; return; }

    int days = readInt("Days kept: ");
    Book& ref = *ptr;                     
    ref.status = AVAILABLE;
    cout << "Book returned. Fine: Rs " << calculateFine(days) << endl;
}

int countRecursive(int i)
{
    if (i >= totalBooks) return 0;        
    return (books[i].status == AVAILABLE ? 1 : 0) + countRecursive(i + 1);
}

long long factorial(int n) 
{
    if (n <= 1) return 1;            
    return n * factorial(n - 1);
}

// ===== COUNT INVENTORY =====
void countInventory() 
{
    int issued = 0;
    float total = 0;
    Book* list[MAX_BOOKS];                  

    for (int i = 0; i < totalBooks; i++) 
    {
        list[i] = &books[i];
        if (list[i]->status == ISSUED) issued++;
        total += list[i]->price;
    }
    for (int i = 0; i < totalBooks; i++) showBook(*list[i]);

    auto average = [](float sum, int n) 
        {
        return n > 0 ? sum / n : 0;
        };

    cout << "Total: " << totalBooks << " | Issued: " << issued
        << " | Available: " << countRecursive(0) << endl;
    cout << "Average price: " << average(total, totalBooks) << endl;
    cout << "Average (round up): " << ceil(average(total, totalBooks)) << endl;
    cout << "Square root of total books: " << sqrt(static_cast<double>(totalBooks)) << endl;
    cout << "Square of total books: " << SQUARE(totalBooks) << endl;

    if (totalBooks <= 15)
        cout << "Ways to arrange the books: " << factorial(totalBooks) << endl;

    const Book* cp = books;                 
    void* vp = &total;                      
    if (totalBooks > 0) cout << "First book: " << cp->title << endl;
    cout << "Total value: " << *static_cast<float*>(vp) << endl;
}