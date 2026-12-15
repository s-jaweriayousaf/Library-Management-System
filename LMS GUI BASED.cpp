
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <string>
#include <cctype>
using namespace std;

#pragma comment(linker, "/SUBSYSTEM:WINDOWS")   // makes it a GUI program (no need to change project settings)
#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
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
    { 101, "C++ Basics", 500, AVAILABLE },
    { 102, "The Physics", 750, AVAILABLE },
    { 103, "Maths Problems", 860, ISSUED },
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
    { 126, "Sherlock Holmes", 1000, ISSUED },
};
int totalBooks = 20;

//  GUI CONTROL IDs AND GLOBAL HANDLES

enum
{
    ID_LIST = 100,
    ID_EDIT_ID, ID_EDIT_TITLE, ID_EDIT_PRICE, ID_EDIT_DAYS, ID_EDIT_SEARCH,
    ID_BTN_ADD, ID_BTN_UPDATE, ID_BTN_ISSUE, ID_BTN_RETURN, ID_BTN_DELETE, ID_BTN_CLEAR,
    ID_BTN_SEARCHID, ID_BTN_SEARCHTITLE,
    ID_BTN_ALL, ID_BTN_AVAIL, ID_BTN_COUNT, ID_BTN_TOTAL,
    ID_LABEL_MSG
};

HWND hMain, hList, hId, hTitle, hPrice, hDays, hSearch, hMsg;

// What the list is currently showing
int    filterMode = 0;      // 0 = all, 1 = available only, 2 = title search, 3 = ID search
string filterText = "";
int    filterId = -1;
bool   refreshing = false;  // true while we are refilling the list


//  SMALL HELPERS
string getText(HWND h)
{
    char buf[256];
    GetWindowTextA(h, buf, 256);
    return string(buf);
}

string trim(string s)
{
    size_t a = s.find_first_not_of(" \t");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

string toLower(string s)
{
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

void setMessage(const string& text)
{
    SetWindowTextA(hMsg, text.c_str());
}

// Input validation: reads a whole number (0 or more) from a text box
bool readNumber(HWND box, const string& fieldName, int& number)
{
    string s = trim(getText(box));

    bool ok = !s.empty() && s.size() <= 9;
    for (size_t i = 0; ok && i < s.size(); i++)
    {
        if (!isdigit((unsigned char)s[i])) ok = false;
    }

    if (!ok)
    {
        setMessage("Invalid input: " + fieldName + " must be a whole number (0 or more). Try again.");
        SetFocus(box);
        return false;
    }

    number = stoi(s);
    return true;
}

//  LIBRARY LOGIC (same ideas as the console version)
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

//  LIST VIEW (the table that shows the books)
void setCell(int row, int col, const string& text)
{
    LVITEMA it = {};
    it.iSubItem = col;
    it.pszText = (LPSTR)text.c_str();
    SendMessageA(hList, LVM_SETITEMTEXTA, row, (LPARAM)&it);
}

// Refill the table according to the current filter. Returns how many rows are shown.
int refreshList()
{
    refreshing = true;
    SendMessageA(hList, LVM_DELETEALLITEMS, 0, 0);

    int row = 0;
    for (int i = 0; i < totalBooks; i++)
    {
        Book& b = books[i];

        bool show = false;
        if (filterMode == 0) show = true;
        else if (filterMode == 1) show = (b.status == AVAILABLE);
        else if (filterMode == 2) show = (toLower(b.title).find(toLower(filterText)) != string::npos);
        else if (filterMode == 3) show = (b.id == filterId);

        if (!show) continue;

        string idText = to_string(b.id);
        LVITEMA item = {};
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = row;
        item.pszText = (LPSTR)idText.c_str();
        item.lParam = b.id;
        SendMessageA(hList, LVM_INSERTITEMA, 0, (LPARAM)&item);

        setCell(row, 1, b.title);
        setCell(row, 2, to_string(b.price));
        setCell(row, 3, b.status == ISSUED ? "Issued" : "Available");
        row++;
    }

    refreshing = false;
    return row;
}

void fillFields(Book* b)
{
    SetWindowTextA(hId, to_string(b->id).c_str());
    SetWindowTextA(hTitle, b->title.c_str());
    SetWindowTextA(hPrice, to_string(b->price).c_str());
}

void clearFields()
{
    SetWindowTextA(hId, "");
    SetWindowTextA(hTitle, "");
    SetWindowTextA(hPrice, "");
    SetWindowTextA(hDays, "");
}

//  BUTTON ACTIONS
void addBook()
{
    if (totalBooks == MAX_BOOKS)
    {
        setMessage("Library is full.");
        return;
    }

    int id, price;
    if (!readNumber(hId, "Book ID", id)) return;

    string title = trim(getText(hTitle));
    if (title.empty())
    {
        setMessage("Please enter a title for the new book.");
        SetFocus(hTitle);
        return;
    }
    if (!readNumber(hPrice, "Price", price)) return;

    if (findBook(id) != nullptr)
    {
        setMessage("This ID already exists.");
        return;
    }

    books[totalBooks].id = id;
    books[totalBooks].title = title;
    books[totalBooks].price = price;
    books[totalBooks].status = AVAILABLE;
    totalBooks++;

    filterMode = 0;
    refreshList();
    clearFields();
    setMessage("Book added.");
}

void issueBook()
{
    int id;
    if (!readNumber(hId, "Book ID", id)) return;

    Book* b = findBook(id);
    if (b == nullptr)
        setMessage("Book not found.");
    else if (b->status == ISSUED)
        setMessage("Already issued.");
    else
    {
        b->status = ISSUED;
        refreshList();
        setMessage("Book issued.");
    }
}

void returnBook()
{
    int id, days;
    if (!readNumber(hId, "Book ID", id)) return;

    Book* b = findBook(id);
    if (b == nullptr)
    {
        setMessage("Book not found.");
        return;
    }
    if (b->status == AVAILABLE)
    {
        setMessage("This book was not issued.");
        return;
    }

    if (!readNumber(hDays, "Days kept", days)) return;

    int fine = 0;
    if (days > 14)
        fine = 150;
    else if (days > 7)
        fine = 50;

    b->status = AVAILABLE;
    refreshList();
    setMessage("Book returned. Fine: Rs " + to_string(fine));
}

void updatePrice()
{
    int id, price;
    if (!readNumber(hId, "Book ID", id)) return;

    Book* b = findBook(id);
    if (b == nullptr)
    {
        setMessage("Book not found.");
        return;
    }
    if (!readNumber(hPrice, "New price", price)) return;

    b->price = price;
    refreshList();
    setMessage("Price updated.");
}

void deleteBook()
{
    int id;
    if (!readNumber(hId, "Book ID", id)) return;

    Book* b = findBook(id);
    if (b == nullptr)
    {
        setMessage("Book not found.");
        return;
    }
    if (b->status == ISSUED)
    {
        setMessage("Return the book before deleting it.");
        return;
    }

    string question = "Delete \"" + b->title + "\" (ID " + to_string(b->id) + ")?";
    if (MessageBoxA(hMain, question.c_str(), "Confirm delete", MB_YESNO | MB_ICONQUESTION) != IDYES)
        return;

    // shift the remaining books one place to the left (pointers, like the console version)
    Book* last = &books[totalBooks - 1];
    while (b < last)
    {
        *b = *(b + 1);
        b++;
    }
    totalBooks--;

    refreshList();
    clearFields();
    setMessage("Book deleted.");
}

void searchById()
{
    if (totalBooks == 0)
    {
        setMessage("There are no books.");
        return;
    }

    int id;
    if (!readNumber(hSearch, "Search ID", id)) return;

    filterMode = 3;
    filterId = id;
    int shown = refreshList();

    if (shown == 0)
        setMessage("Book not found.");
    else
    {
        fillFields(findBook(id));
        setMessage("Book found. Use the buttons on the right to issue or return it.");
    }
}

void searchByTitle()
{
    string title = trim(getText(hSearch));
    if (title.empty())
    {
        setMessage("Please type a title (or part of a title) in the search box.");
        SetFocus(hSearch);
        return;
    }

    filterMode = 2;
    filterText = title;
    int shown = refreshList();

    if (shown == 0)
        setMessage("Book not found.");
    else
        setMessage(to_string(shown) + " book(s) found.");
}

void showAll()
{
    filterMode = 0;
    refreshList();
    setMessage("Showing all books.");
}

void showAvailable()
{
    filterMode = 1;
    int count = refreshList();

    if (count == 0)
        setMessage("No books are available.");
    else
        setMessage("Showing " + to_string(count) + " available book(s).");
}

void countInventory()
{
    int issued = 0;
    for (int i = 0; i < totalBooks; i++)
    {
        if (books[i].status == ISSUED) issued++;
    }

    string report = "Total books: " + to_string(totalBooks) + "\n"
                  + "Issued: " + to_string(issued) + "\n"
                  + "Available: " + to_string(totalBooks - issued);

    if (totalBooks <= 20)
        report += "\nWays to arrange the books: " + to_string(factorial(totalBooks));

    MessageBoxA(hMain, report.c_str(), "Inventory", MB_OK | MB_ICONINFORMATION);
    setMessage("Inventory counted.");
}

void showTotalValue()
{
    int total = 0;
    for (int i = 0; i < totalBooks; i++)
    {
        total = total + books[i].price;
    }

    string text = "Total value of books: Rs " + to_string(total);
    MessageBoxA(hMain, text.c_str(), "Total Value", MB_OK | MB_ICONINFORMATION);
    setMessage(text);
}

//  BUILDING THE WINDOW
HWND make(const char* cls, const char* text, DWORD style, int x, int y, int w, int h,
          int id = 0, DWORD exStyle = 0)
{
    HWND c = CreateWindowExA(exStyle, cls, text, WS_CHILD | WS_VISIBLE | style,
                             x, y, w, h, hMain, (HMENU)(INT_PTR)id,
                             GetModuleHandleA(NULL), NULL);
    SendMessageA(c, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
    return c;
}

HWND label(const char* text, int x, int y, int w)
{
    return make("STATIC", text, SS_LEFT, x, y, w, 18);
}

HWND edit(int x, int y, int w, int id)
{
    return make("EDIT", "", ES_AUTOHSCROLL | WS_TABSTOP, x, y, w, 24, id, WS_EX_CLIENTEDGE);
}

HWND button(const char* text, int x, int y, int w, int id)
{
    return make("BUTTON", text, BS_PUSHBUTTON | WS_TABSTOP, x, y, w, 30, id);
}

void createControls()
{
    // table of book
    hList = make("SysListView32", "",
                 WS_BORDER | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                 10, 10, 540, 410, ID_LIST);
    SendMessageA(hList, LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    const char* names[4] = { "ID", "Title", "Price (Rs)", "Status" };
    int widths[4] = { 60, 260, 90, 100 };
    for (int i = 0; i < 4; i++)
    {
        LVCOLUMNA col = {};
        col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
        col.pszText = (LPSTR)names[i];
        col.cx = widths[i];
        col.iSubItem = i;
        SendMessageA(hList, LVM_INSERTCOLUMNA, i, (LPARAM)&col);
    }

    //  book details box 
    make("BUTTON", " Book Details ", BS_GROUPBOX, 565, 10, 305, 250);
    label("Book ID", 580, 35, 200);
    hId = edit(580, 53, 275, ID_EDIT_ID);
    label("Title", 580, 83, 200);
    hTitle = edit(580, 101, 275, ID_EDIT_TITLE);
    SendMessageA(hTitle, EM_SETLIMITTEXT, 60, 0);
    label("Price (Rs)", 580, 131, 200);
    hPrice = edit(580, 149, 275, ID_EDIT_PRICE);
    label("Days kept (needed only when returning)", 580, 179, 270);
    hDays = edit(580, 197, 275, ID_EDIT_DAYS);

    // action buttons 
    make("BUTTON", " Actions ", BS_GROUPBOX, 565, 270, 305, 150);
    button("Add Book", 580, 295, 135, ID_BTN_ADD);
    button("Update Price", 725, 295, 130, ID_BTN_UPDATE);
    button("Issue Book", 580, 335, 135, ID_BTN_ISSUE);
    button("Return Book", 725, 335, 130, ID_BTN_RETURN);
    button("Delete Book", 580, 375, 135, ID_BTN_DELETE);
    button("Clear Fields", 725, 375, 130, ID_BTN_CLEAR);

    // search and reports 
    make("BUTTON", " Search and Reports ", BS_GROUPBOX, 10, 430, 860, 100);
    label("Search (ID or title):", 25, 460, 130);
    hSearch = edit(160, 456, 200, ID_EDIT_SEARCH);
    button("Search by ID", 375, 453, 120, ID_BTN_SEARCHID);
    button("Search by Title", 505, 453, 120, ID_BTN_SEARCHTITLE);
    button("Show All", 25, 490, 140, ID_BTN_ALL);
    button("Show Available", 175, 490, 140, ID_BTN_AVAIL);
    button("Count Inventory", 325, 490, 140, ID_BTN_COUNT);
    button("Show Total Value", 475, 490, 150, ID_BTN_TOTAL);

    // message bar
    hMsg = make("STATIC", "Welcome to the Library Management System.", SS_LEFT, 10, 545, 860, 36);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
        hMain = hwnd;
        createControls();
        refreshList();
        return 0;

    case WM_COMMAND:
        if (HIWORD(wp) == BN_CLICKED)
        {
            switch (LOWORD(wp))
            {
            case ID_BTN_ADD:         addBook(); break;
            case ID_BTN_UPDATE:      updatePrice(); break;
            case ID_BTN_ISSUE:       issueBook(); break;
            case ID_BTN_RETURN:      returnBook(); break;
            case ID_BTN_DELETE:      deleteBook(); break;
            case ID_BTN_CLEAR:       clearFields(); setMessage("Fields cleared."); break;
            case ID_BTN_SEARCHID:    searchById(); break;
            case ID_BTN_SEARCHTITLE: searchByTitle(); break;
            case ID_BTN_ALL:         showAll(); break;
            case ID_BTN_AVAIL:       showAvailable(); break;
            case ID_BTN_COUNT:       countInventory(); break;
            case ID_BTN_TOTAL:       showTotalValue(); break;
            }
        }
        return 0;

    case WM_NOTIFY:
    {
        NMHDR* h = (NMHDR*)lp;
        if (h->idFrom == ID_LIST && h->code == LVN_ITEMCHANGED && !refreshing)
        {
            NMLISTVIEW* nm = (NMLISTVIEW*)lp;
            // a row has just become selected: copy its details into the text boxes
            if ((nm->uNewState & LVIS_SELECTED) && !(nm->uOldState & LVIS_SELECTED))
            {
                Book* b = findBook((int)nm->lParam);
                if (b != nullptr) fillFields(b);
            }
        }
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow)
{
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_LISTVIEW_CLASSES };
    InitCommonControlsEx(&icc);

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "LibraryGUI";
    RegisterClassA(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r = { 0, 0, 880, 590 };
    AdjustWindowRect(&r, style, FALSE);

    HWND win = CreateWindowA("LibraryGUI", "Library Management System", style | WS_VISIBLE,
                             CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top,
                             NULL, NULL, hInst, NULL);
    if (win == NULL) return 0;
    ShowWindow(win, nShow);

    MSG m;
    while (GetMessageA(&m, NULL, 0, 0))
    {
        if (!IsDialogMessageA(win, &m))  
        {
            TranslateMessage(&m);
            DispatchMessageA(&m);
        }
    }
    return (int)m.wParam;
}
