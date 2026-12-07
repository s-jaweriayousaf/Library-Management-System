#include <iostream>
#include <string>
#include <cmath>        
#include <cstdlib>      
#include <ctime>        
using namespace std;

#define MAX_BOOKS 50                   
#define SQUARE(x) ((x) * (x))          

enum Status { AVAILABLE, ISSUED };    
struct Book {                          
    int id;
    string title;
    float price;
    Status status;
};

Book books[MAX_BOOKS];                 
int totalBooks = 0;                     

inline bool isFull() 
{                 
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
        cout << "Ghalat input, dobara likhein.\n";
    }
    cin.ignore(1000, '\n');             
    return value;
}

Book* findBook(int id)
{
    Book* p = books;
    for (int i = 0; i < totalBooks; i++, p++)
    {
        if (p->id == id) return p;
    }
    return nullptr;
}

void showBook(const Book& b) 
{       
    cout << "ID: " << b.id << " | " << b.title << " | Rs " << b.price
        << " | " << (b.status == AVAILABLE ? "Available" : "Issued") << endl;
}

void loadSample() 
{                     
    Book b1 = { 101, "C++ Basics", 500.5f, AVAILABLE };
    Book b2 = { 102, "Physics", 750.0f, AVAILABLE };
    books[0] = b1;
    books[1] = b2;
    totalBooks = 2;
}