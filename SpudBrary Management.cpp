/* Name: Peter Gorelik
 * Project: SpudBrary Book Management
 * Date: 07/13/25
 * Desc: To deepen your understanding of C++ on struct definitions, array manipulations, and function usage.
*/

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

//limit for array
const int MAX_BOOKS = 10;

//struct and function protoypes
struct Book
{
    string title;
    string author;
    int pubYear;
    int id;
};
void addBook(Book books [], int& count, int& nextId);
void displayBooks(const Book books[], int count);
void removeBook(Book books[], int& count);


int main()
{
    Book books[MAX_BOOKS];
    //variable to hold book count
    int count = 0;
    //variable to hold ID number
    int nextId = 1;
    //user input for list
    int choice;

    do
    {
        //display list
        cout << "Welcome to the Library Management System" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Remove Book" << endl;
        cout << "3. Display Books" << endl;
        cout << "4. Exit" << endl;
        cout << "Choose an option: ";

        cin >> choice;
        cin.ignore();

        //if statements that correlate to each function for the list
        if (choice == 1) {
            addBook(books, count, nextId);
        }
        else if (choice == 2)
        {
            removeBook(books, count);
        }
        else if (choice == 3)
        {
            cout << endl;
            cout << "Books In Library: " << endl;
            displayBooks(books, count);
        }
        else if (choice == 4)
        {
            cout << "Exiting the program..." << endl;
            break;
        }
        else
        {
            cout << "Invalid option. Please try again." << endl;
        }
    } while (choice != 4);

    return 0;
}

//add a book function
void addBook(Book books [], int& count, int& nextId)
{
    //if books entered reach more than 10, say full
    if (count >= MAX_BOOKS)
    {
        cout << "Library is full!" << endl;
        return;
    }

    //variables to hold title, author, and year user input
    string title;
    string author;
    int year;

    //allow user to enter characters for title
    cout << "Enter book title (15 characters max): ";
    getline(cin, title);
    //if title gets truncated (over 15), display truncate message
    if (title.length() > 15) {
        title = title.substr(0,15);
        cout << "Note: Title has been truncated to 15 characters." << endl;
    }

    //allow user to enter characters for author
    cout << "Enter book author (30 characters max): ";
    getline(cin, author);
    //if author gets truncated (over 30), display truncate message
    if (author.length() > 30) {
        author= author.substr(0, 30);
        cout << "Note: Author name has been truncated to 30 characters" << endl;
    }

    //allow user to input year
    cout << "Enter publication year: ";
    cin >> year;
    cin.ignore();

    //after each book, add 1 to count and nextID to create list
    books[count] = {title, author, year, nextId++};
    count++;

    //success message
    cout << "Book added successfully!" << endl;
}

//function to display list
void displayBooks(const Book books[], int count)
{
    //formatting for list
    for (int i = 0; i < count; i++)
    {
        cout << right
     << "ID: " << setw(2) << books[i].id << ",  "
     << "Title: " << setw(16) << books[i].title << ",  "
     << "Author: " << setw(31) << left << books[i].author << ",  "
     << "Year: " << setw(4) << books[i].pubYear
     << endl;
    }
}

//function to remove a book
void removeBook(Book books[], int& count)
{
    //variable to hold user input ID
    int id;
    cout << "Enter book ID to remove: ";
    cin >> id;
    cin.ignore();

    bool located = false;
    //loop to go through array and find potential ID to remove
    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            located = true;
            //shift books to fill the gap
            for (int j = i; j < count - 1; j++)
            {
                books[j] = books[j + 1];
            }
            count--;
            cout << "Book removed successfully!" << endl;
            break;
        }
    }
    //failed to find book message
    if (!located)
    {
        cout << "Book ID not found." << endl;
    }
}