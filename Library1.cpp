#include <iostream>
#include <iomanip>
#include <cstdlib>
using namespace std;

// Index Maximum

const int maxUsers = 100;
const int maxBooks = 100;
const int maxBorrows = 10;

// Admin Authencaction

const string adminUsername = "admin";
const string adminPassword = "1234";

// User Authencaction

string usernames[maxUsers];
string passwords[maxUsers];
int countUser = 0;

// Book Data

int bookId[maxBooks] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
string bookTitle[maxBooks] = {
    "To Kill a Mockingbird",
    "1984",
    "The Great Gatsby",
    "The Catcher in the Rye",
    "Pride and Prejudice",
    "Sapiens: A Brief History of Humankind",
    "The Hobbit",
    "The Da Vinci Code",
    "The Alchemist",
    "Atomic Habits"};
string bookAuthor[maxBooks] = {
    "Harper Lee",
    "George Orwell",
    "F. Scott Fitzgerald",
    "J.D. Salinger",
    "Jane Austen",
    "Yuval Noah Harari",
    "J.R.R. Tolkien",
    "Dan Brown",
    "Paulo Coelho",
    "James Clear"};
string bookCategory[maxBooks] = {
    "Fiction",
    "Dystopian",
    "Classic",
    "Coming-of-Age",
    "Romance",
    "Non-fiction",
    "Fantasy",
    "Thriller",
    "Adventure/Fiction",
    "Self-help"};
string bookPublish[maxBooks] = {
    "July 11, 1960",
    "June 8, 1949",
    "April 10, 1925",
    "July 16, 1951",
    "January 28, 1813",
    "2011",
    "September 21, 1937",
    "March 18, 2003",
    "1988",
    "October 16, 2018"};
bool borrowed[maxBooks] = {false, false, false, false, false, false, false, false, false, false};
int countBooks = 10;

// Information of Borrowing

int borrowedBook[maxUsers][maxBorrows];
bool verifyStatus[maxUsers][maxBorrows];
int countBorrowed[maxUsers];
string borrowedDate[maxUsers][maxBorrows];
string returnDate[maxUsers][maxBorrows];

// Enter to return function

void pressToEnter()
{
    cin.ignore(200, '\n');
    cout << "\nPress enter to return...";
    cin.get();
}

// Option invalided switch case to disable loop

int getValidChoice()
{
    int choice;
    while (true)
    {
        cout << "Choice: ";
        cin >> choice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(200, '\n');
            cout << "Invalid input. Please enter a number.\n";
        }
        else
        {
            cin.ignore(200, '\n');
            return choice;
        }
    }
}

void additionBookData()
{
    if (countBooks >= maxBooks)
    {
        cout << "Library stock is full.You can't add anymore." << endl;
        pressToEnter();
        return;
    }
    int newID;
    cout << "Insert id book : ";
    cin >> newID;
    for (int i = 0; i < countBooks; i++)
    {
        if (bookId[i] == newID)
        {
            cout << "Id " << bookId[i] << " is existed.You can't duplicate on this." << endl;
            pressToEnter();
            return;
        }
    }
    bookId[countBooks] = newID;
    cin.ignore();
    cout << "Insert title : ";
    getline(cin, bookTitle[countBooks]);
    cout << "Insert author : ";
    getline(cin, bookAuthor[countBooks]);
    cout << "Insert category : ";
    getline(cin, bookCategory[countBooks]);
    cout << "Insert publish : ";
    getline(cin, bookPublish[countBooks]);

    borrowed[countBooks] = false;
    countBooks++;
    cout << "Book is inserted successfully by id : " << bookId[countBooks - 1] << endl;
    pressToEnter();
}
void displayBooksData()
{
    if (countBooks == 0)
    {
        cout << "None books in library stock." << endl;
        pressToEnter();
        return;
    }
    cout << endl
         << left << setw(30) << "ID"
         << left << setw(60) << "Title"
         << left << setw(30) << "Author"
         << left << setw(30) << "Category"
         << left << setw(30) << "Publish"
         << left << setw(30) << "Status"
         << endl;
    for (int i = 0; i < 200; i++)
    {
        cout << "-";
    }
    for (int i = 0; i < countBooks; i++)
    {
        cout << endl
             << left << setw(30) << bookId[i]
             << left << setw(60) << bookTitle[i]
             << left << setw(30) << bookAuthor[i]
             << left << setw(30) << bookCategory[i]
             << left << setw(30) << bookPublish[i]
             << left << setw(30) << (borrowed[i] ? "Borrowed" : "Available")
             << endl;
    }
    pressToEnter();
}
void searchBook()
{
    int id;
    cout << "Enter book id to search: ";
    cin >> id;

    for (int i = 0; i < countBooks; i++)
    {
        if (bookId[i] == id)
        {
            cout << endl
                 << left << setw(30) << "ID"
                 << left << setw(60) << "Title"
                 << left << setw(30) << "Author"
                 << left << setw(30) << "Category"
                 << left << setw(30) << "Publish"
                 << left << setw(30) << "Status"
                 << endl;
            for (int i = 0; i < 200; i++)
            {
                cout << "-";
            }
            cout << endl
                 << left << setw(30) << bookId[i]
                 << left << setw(60) << bookTitle[i]
                 << left << setw(30) << bookAuthor[i]
                 << left << setw(30) << bookCategory[i]
                 << left << setw(30) << bookPublish[i]
                 << left << setw(30) << (borrowed[i] ? "Borrowed" : "Available")
                 << endl;
            pressToEnter();
            return;
        }
    }
    cout << "Book is not found.\n";
    pressToEnter();
}

void deleteBook()
{
    int id;
    cout << "Enter book id to delete: ";
    cin >> id;

    for (int i = 0; i < countBooks; i++)
    {
        if (bookId[i] == id)
        {
            // Shift all data left to remove the book
            for (int j = i; j < countBooks - 1; j++)
            {
                bookId[j] = bookId[j + 1];
                bookTitle[j] = bookTitle[j + 1];
                bookAuthor[j] = bookAuthor[j + 1];
                borrowed[j] = borrowed[j + 1];
            }
            countBooks--;

            for (int k = 0; k < countBooks; k++)
            {
                bookId[k] = k + 1;
            }

            cout << "Book is deleted from library stock.\n";
            pressToEnter();
            return;
        }
    }
    cout << "Book not found.\n";
    pressToEnter();
}
void updateBookData()
{
    if (countBooks == 0)
    {
        cout << "No books available to update." << endl;
        pressToEnter();
        return;
    }

    int id;
    cout << "Enter the ID of the book you want to update: ";
    cin >> id;

    int index = -1;
    for (int i = 0; i < countBooks; i++)
    {
        if (bookId[i] == id)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "Book with ID " << id << " not found." << endl;
        pressToEnter();
        return;
    }

    cin.ignore();
    cout << "\n--- Current Book Info ---\n";
    cout << "Title: " << bookTitle[index] << endl;
    cout << "Author: " << bookAuthor[index] << endl;
    cout << "Category: " << bookCategory[index] << endl;
    cout << "Publish: " << bookPublish[index] << endl;

    string newInput;

    cout << "\nEnter new title (leave blank to keep current): ";
    getline(cin, newInput);
    if (!newInput.empty())
        bookTitle[index] = newInput;

    cout << "Enter new author (leave blank to keep current): ";
    getline(cin, newInput);
    if (!newInput.empty())
        bookAuthor[index] = newInput;

    cout << "Enter new category (leave blank to keep current): ";
    getline(cin, newInput);
    if (!newInput.empty())
        bookCategory[index] = newInput;

    cout << "Enter new publish info (leave blank to keep current): ";
    getline(cin, newInput);
    if (!newInput.empty())
        bookPublish[index] = newInput;

    cout << "Book with ID " << id << " has been updated." << endl;
    pressToEnter();
}

void registerUser()
{
    if (countUser >= maxUsers)
    {
        cout << "User limit reached.\n";
        pressToEnter();
        return;
    }

    string username, password;
    cout << "Enter new username: ";
    cin >> username;

    for (int i = 0; i < countUser; i++)
    {
        if (usernames[i] == username)
        {
            cout << "Username is already existed.\n";
            pressToEnter();
            return;
        }
    }

    cout << "Enter password: ";
    cin >> password;

    usernames[countUser] = username;
    passwords[countUser] = password;
    countUser++;

    cout << "Registration successful. You can login now.\n";
    pressToEnter();
}

int loginUser()
{
    string username, password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    for (int i = 0; i < countUser; i++)
    {
        if (usernames[i] == username && passwords[i] == password)
        {
            return i;
        }
    }
    return -1;
}
void loanBook(int userIndex)
{
    if (countBorrowed[userIndex] >= maxBorrows)
    {
        cout << "You reached the max number of borrowed books.\n";
        pressToEnter();
        return;
    }

    int id;
    cout << "Enter Book ID to borrow: ";
    cin >> id;

    int bookPos = -1;
    for (int i = 0; i < countBooks; i++)
    {
        if (bookId[i] == id)
        {
            bookPos = i;
            break;
        }
    }
    if (bookPos == -1 || borrowed[bookPos])
    {
        cout << "Book not available or Book is borrowed.\n";
        pressToEnter();
        return;
    }

    cin.ignore();
    string bDate;
    cout << "Enter Borrow Date (e.g., 2025-07-16): ";
    getline(cin, bDate);

    borrowed[bookPos] = true;
    int pos = countBorrowed[userIndex];
    borrowedBook[userIndex][pos] = id;
    verifyStatus[userIndex][pos] = false;
    borrowedDate[userIndex][pos] = bDate;
    returnDate[userIndex][pos] = "";
    countBorrowed[userIndex]++;

    cout << "Book is borrowed successfully.\n";
    pressToEnter();
}

void returnBook(int userIndex)
{
    int id;
    cout << "Enter Book ID to return: ";
    cin >> id;

    int pos = -1;
    for (int i = 0; i < countBorrowed[userIndex]; i++)
    {
        if (borrowedBook[userIndex][i] == id && !verifyStatus[userIndex][i])
        {
            pos = i;
            break;
        }
    }

    if (pos == -1)
    {
        cout << "You have not borrowed this book or already returned it.\n";
        pressToEnter();
        return;
    }

    cin.ignore();
    string rDate;
    cout << "Enter Return Date (e.g., 2025-07-20): ";
    getline(cin, rDate);

    verifyStatus[userIndex][pos] = true;
    returnDate[userIndex][pos] = rDate;

    for (int i = 0; i < countBooks; i++)
    {
        if (bookId[i] == id)
        {
            borrowed[i] = false;
            break;
        }
    }
    cout << "Book is returned successfully.\n";
    pressToEnter();
}
void displayUserHistory(int userIndex)
{
    cout << "\n--- Your Borrowing History ---\n";
    cout << "User: " << usernames[userIndex] << "\n";

    if (countBorrowed[userIndex] == 0)
    {
        cout << "You have not borrowed any books yet.\n";
        pressToEnter();
        return;
    }

    for (int j = 0; j < countBorrowed[userIndex]; j++)
    {
        int borrowId = borrowedBook[userIndex][j];

        string title = "Unknown";
        for (int k = 0; k < countBooks; k++)
        {
            if (bookId[k] == borrowId)
            {
                title = bookTitle[k];
                break;
            }
        }

        cout << endl
             << left << setw(30) << "Book ID"
             << left << setw(50) << "Title"
             << left << setw(30) << "Borrow Date"
             << left << setw(30) << "Status"
             << left << setw(30) << "Return Date"
             << endl;

        for(int i =0 ;i<200;i++){
            cout << "-";
        }

        cout << endl
             << left << setw(30) << borrowId
             << left << setw(50) << title
             << left << setw(30) << borrowedDate[userIndex][j]
             << left << setw(30) << (verifyStatus[userIndex][j] ? "Returned" : "Borrowed");
        if (verifyStatus[userIndex][j])
        {
            cout << left << setw(30) << returnDate[userIndex][j];
        }
    }

    pressToEnter();
}

void displayUsersAndBorrowedBooks()
{
    if (countUser == 0)
    {
        cout << "None users registered yet.\n";
        pressToEnter();
        return;
    }

    cout << "\n--- History---\n";
    for (int i = 0; i < countUser; i++)
    {
        cout << "\n"
             << i + 1 << ". " << usernames[i] << "\n";
        if (countBorrowed[i] == 0)
        {
            cout << "No books has been borrowed.\n";
            pressToEnter();
        }
        else
        {
            for (int j = 0; j < countBorrowed[i]; j++)
            {
                int borrowId = borrowedBook[i][j];
                string title = "Unknown";
                for (int k = 0; k < countBooks; k++)
                {
                    if (bookId[k] == borrowId)
                    {
                        title = bookTitle[k];
                        break;
                    }
                }
                cout << endl
                     << left << setw(30) << "Book ID"
                     << left << setw(50) << "Title: "
                     << left << setw(30) << "Borrow Date: "
                     << left << setw(30) << "Status: "
                     << left << setw(30) << "Return Date: "
                     << endl;

                for(int i=0 ;i < 200;i++){
                    cout << "-";
                }

                cout << endl
                     << left << setw(30) << bookId[i]
                     << left << setw(50) << bookTitle[i]
                     << left << setw(30) << borrowedDate[i][j]
                     << left << setw(30) << (verifyStatus[i][j] ? "Returned" : "Borrowed");
                if (verifyStatus[i][j])
                {
                    cout << left << setw(30) << returnDate[i][j] << endl;
                }
                cout << "\n"
                     << string(200, '-') << endl;
            }
        }
    }
    pressToEnter();
}

void searchUser()
{
    if (countUser == 0)
    {
        cout << "None users registered yet.\n";
        pressToEnter();
        return;
    }

    string query;
    cout << "Enter username to search: ";
    cin >> query;

    for (int i = 0; i < countUser; i++)
    {
        if (usernames[i] == query)
        {
            cout << "\n👤 Username: " << usernames[i] << "\n";
            if (countBorrowed[i] == 0)
            {
                cout << "No books borrowed.\n";
            }
            else
            {
                cout << "Borrowed Books:\n";
                for (int j = 0; j < countBorrowed[i]; j++)
                {
                    int borrowId = borrowedBook[i][j];
                    string title = "Unknown";
                    for (int k = 0; k < countBooks; k++)
                    {
                        if (bookId[k] == borrowId)
                        {
                            title = bookTitle[k];
                            break;
                        }
                    }
                    cout << endl
                         << left << setw(30) << "Book ID"
                         << left << setw(50) << "Title: "
                         << left << setw(30) << "Borrow Date: "
                         << left << setw(30) << "Status: "
                         << left << setw(30) << "Return Date: "
                         << endl;

                    for (int i = 0; i < 200; i++)
                    {
                        cout << "-";
                    }

                    cout << endl
                         << left << setw(30) << bookId[i]
                         << left << setw(50) << title[i]
                         << left << setw(30) << borrowedDate[i][j]
                         << left << setw(30) << (verifyStatus[i][j] ? "Returned" : "Borrowed");
                    if (verifyStatus[i][j])
                    {
                        cout << left << setw(30) << returnDate[i][j];
                    }
                    cout << "\n";
                }
            }
            pressToEnter();
            return;
        }
    }
    cout << "Username is not found.\n";
    pressToEnter();
}

void adminMenu()
{
    int choice;
    do
    {
        system("cls");
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Book\n";
        cout << "2. Delete Book\n";
        cout << "3. Update Book\n";
        cout << "4. Search Book\n";
        cout << "5. Display Books\n";
        cout << "6. History\n";
        cout << "7. Search User\n";
        cout << "8. Logout\n";
        choice = getValidChoice();

        switch (choice)
        {
        case 1:
            system("cls");
            additionBookData();
            break;
        case 2:
            system("cls");
            deleteBook();
            break;
        case 3:
            system("cls");
            updateBookData();
            break;
        case 4:
            system("cls");
            searchBook();
            break;
        case 5:
            system("cls");
            displayBooksData();
            break;
        case 6:
            system("cls");
            displayUsersAndBorrowedBooks();
            break;
        case 7:
            system("cls");
            searchUser();
            break;
        case 8:
            system("cls");
            cout << "Logging out...\n";
            pressToEnter();
            break;
        default:
            system("cls");
            cout << "Invalid choice.\n";
            pressToEnter();
            break;
        }
    } while (choice != 8);
}

void userMenu(string username, int userIndex)
{
    int choice;
    do
    {
        system("cls");
        cout << "\n--- User Menu (" << username << ") ---\n";
        cout << "1. Display Books\n";
        cout << "2. Search Book\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. History\n";
        cout << "6. Logout\n";
        choice = getValidChoice();

        switch (choice)
        {
        case 1:
            system("cls");
            displayBooksData();
            break;
        case 2:
            system("cls");
            searchBook();
            break;
        case 3:
            system("cls");
            loanBook(userIndex);
            break;
        case 4:
            system("cls");
            returnBook(userIndex);
            break;
        case 5:
            system("cls");
            displayUserHistory(userIndex);
            break;
        case 6:
            system("cls");
            cout << "Logging out...\n";
            pressToEnter();
            break;
        default:
            system("cls");
            cout << "Invalid choice.\n";
            pressToEnter();
            break;
        }
    } while (choice != 6);
}

bool loginAdmin()
{
    string username, password;
    cout << "Admin Username: ";
    cin >> username;
    cout << "Admin Password: ";
    cin >> password;
    return (username == adminUsername && password == adminPassword);
}

int main()
{
    int mainChoice;
    do
    {
        system("cls");
        cout << "Welcome to Library Management System!\n";
        cout << "\n=== Main Menu ===\n";
        cout << "1. Register (User)\n";
        cout << "2. Login as User\n";
        cout << "3. Login as Admin\n";
        cout << "4. Exit\n";
        mainChoice = getValidChoice();

        switch (mainChoice)
        {
        case 1:
            system("cls");
            registerUser();
            break;
        case 2:
        {
            system("cls");
            int userIndex = loginUser();
            if (userIndex != -1)
            {
                cout << "User logged in: " << usernames[userIndex] << "\n";
                pressToEnter();
                userMenu(usernames[userIndex], userIndex);
            }
            else
            {
                cout << "Invalid user credentials.\n";
                pressToEnter();
            }
            break;
        }
        case 3:
            system("cls");
            if (loginAdmin())
            {
                cout << "Admin logged in.\n";
                pressToEnter();
                adminMenu();
            }
            else
            {
                cout << "Invalid admin credentials.\n";
                pressToEnter();
            }
            break;
        case 4:
            cout << "Goodbye!\n";
            pressToEnter();
            break;
        default:
            cout << "Invalid option.\n";
            pressToEnter();
            break;
        }
    } while (mainChoice != 4);
    return 0;
}
