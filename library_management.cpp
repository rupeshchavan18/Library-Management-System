#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Library
{
public:
    void addBook()
    {
        int id;
        string title, author;

        ofstream file("books.txt", ios::app);

        cout << "\nEnter Book ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        file << id << "|" << title << "|" << author << "|Available" << endl;

        file.close();

        cout << "\nBook Added Successfully!\n";
    }

    void displayBooks()
    {
        ifstream file("books.txt");

        string line;

        cout << "\n===== BOOK RECORDS =====\n";

        while (getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }

    void searchByTitle()
    {
        string searchTitle;
        string line;

        cin.ignore();

        cout << "\nEnter Title: ";
        getline(cin, searchTitle);

        ifstream file("books.txt");

        bool found = false;

        while (getline(file, line))
        {
            if (line.find(searchTitle) != string::npos)
            {
                cout << line << endl;
                found = true;
            }
        }

        file.close();

        if (!found)
            cout << "\nBook Not Found!\n";
    }

    void searchByAuthor()
    {
        string searchAuthor;
        string line;

        cin.ignore();

        cout << "\nEnter Author Name: ";
        getline(cin, searchAuthor);

        ifstream file("books.txt");

        bool found = false;

        while (getline(file, line))
        {
            if (line.find(searchAuthor) != string::npos)
            {
                cout << line << endl;
                found = true;
            }
        }

        file.close();

        if (!found)
            cout << "\nAuthor Not Found!\n";
    }

    void issueBook()
    {
        int bookId;
        string line;

        cout << "\nEnter Book ID to Issue: ";
        cin >> bookId;

        ifstream file("books.txt");
        ofstream temp("temp.txt");

        bool found = false;

        while (getline(file, line))
        {
            string idStr = to_string(bookId);

            if (line.find(idStr + "|") == 0 &&
                line.find("Available") != string::npos)
            {
                size_t pos = line.find("Available");
                line.replace(pos, 9, "Issued");
                found = true;
            }

            temp << line << endl;
        }

        file.close();
        temp.close();

        remove("books.txt");
        rename("temp.txt", "books.txt");

        if (found)
            cout << "\nBook Issued Successfully!\n";
        else
            cout << "\nBook Not Available or Not Found!\n";
    }

    void returnBook()
    {
        int bookId;
        string line;

        cout << "\nEnter Book ID to Return: ";
        cin >> bookId;

        ifstream file("books.txt");
        ofstream temp("temp.txt");

        bool found = false;

        while (getline(file, line))
        {
            string idStr = to_string(bookId);

            if (line.find(idStr + "|") == 0 &&
                line.find("Issued") != string::npos)
            {
                size_t pos = line.find("Issued");
                line.replace(pos, 6, "Available");
                found = true;
            }

            temp << line << endl;
        }

        file.close();
        temp.close();

        remove("books.txt");
        rename("temp.txt", "books.txt");

        if (found)
            cout << "\nBook Returned Successfully!\n";
        else
            cout << "\nBook Not Found!\n";
    }
};

int main()
{
    Library lib;

    int choice;

    do
    {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search By Title\n";
        cout << "4. Search By Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            lib.addBook();
            break;

        case 2:
            lib.displayBooks();
            break;

        case 3:
            lib.searchByTitle();
            break;

        case 4:
            lib.searchByAuthor();
            break;

        case 5:
            lib.issueBook();
            break;

        case 6:
            lib.returnBook();
            break;

        case 7:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
