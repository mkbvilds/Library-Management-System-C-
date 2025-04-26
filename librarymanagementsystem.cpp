#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>


using namespace std;

struct User;
struct Member;
struct Book;

struct User {
    string username;
    string password;
};


struct Member {
    string memberName;
    string admissionNumber;
    string CLASS;
    vector<int> borrowedBooks;  // Store book numbers of borrowed books
};

struct Book {
    int bookNumber;
    string bookTitle;
    string department;
    bool borrowed;
    string borrowedBy;  // New field to store member info
    string borrowerAdmissionNumber;  // Member who borrowed the book
    time_t dueDate;  // Due date for the borrowed book
};



struct BorrowingInfo {
    string memberName;
    int bookNumber;
    time_t borrowDate;
    time_t returnDueDate;
    bool returned;
};



void updateBooksFile(const std::vector<Book>& books);
void updateMembersFile(const std::vector<Member>& members);
const Book& findBookByNumber(const vector<Book>& books, int bookNumber);
void borrowBook(vector<Book>& books, vector<Member>& members);
void returnBook(vector<Book>& books, vector<Member>& members);
void generateBookBorrowingHistoryReport(const vector<Book>& books);



bool isAdmissionNumTaken(const vector<Member>& members, const string& admissionNumber) {
    for (const Member& member : members) {
        if (member.admissionNumber == admissionNumber) {
            return true;
        }
    }
    return false;
}
 
bool isUsernameTaken(const vector<User>& users, const string& username) {
    for (const User& user : users) {
        if (user.username == username) {
            return true;
        }
    }
    return false;
}

bool compareMembers(const Member& a, const Member& b) {
    return a.admissionNumber < b.admissionNumber;
}

bool isBookNumberTaken(const vector<Book>& books, int bookNumber) {
    for (const Book& book : books) {
        if (book.bookNumber == bookNumber) {
            return true;
        }
    }
    return false;
}
const Book& findBookByNumber(const vector<Book>& books, int bookNumber) {
    for (const Book& book : books) {
        if (book.bookNumber == bookNumber) {
            return book;
        }
    }
    // This should not happen if book numbers are unique
    throw runtime_error("Book not found by number.");
}


void signUp(vector<User>& users) {
    User newUser;
    cout << "Enter a username: ";
    cin >> newUser.username;

    while (isUsernameTaken(users, newUser.username)) {
        cout << "Username already taken. Enter a different username: ";
        cin >> newUser.username;
    }

    cout << "Enter a password: ";
    cin >> newUser.password;

    users.push_back(newUser);

    // Save user data to a file
    ofstream outFile("users.txt", ios::app); // Open the file in append mode
    if (outFile.is_open()) {
        outFile << newUser.username << ' ' << newUser.password << '\n';
        outFile.close();
        cout << "Sign-up successful!" << endl;
    } else {
        cout << "Error saving user data to file." << endl;
    }
}

bool signIn(const vector<User>& users, const string& username, const string& password) {
    for (const User& user : users) {
        if (user.username == username && user.password == password) {
            return true;
        }
    }
    return false;
}

vector<User> loadUsersFromFile() {
    vector<User> users;
    ifstream inFile("users.txt");
    if (inFile.is_open()) {
        User user;
        while (inFile >> user.username >> user.password) {
            users.push_back(user);
        }
        inFile.close();
    }
    return users;
}
vector<Member> loadMembersFromFile() {
    vector<Member> members;
    ifstream inFile("members.txt");
    if (inFile.is_open()) {
        Member member;
        while (inFile >> member.admissionNumber >> member.memberName >> member.CLASS) {
            members.push_back(member);
        }
        inFile.close();
    }
    return members;
}

// Load books from file
vector<Book> loadBooksFromFile() {
    vector<Book> books;
    ifstream inFile("books.txt");
    if (inFile.is_open()) {
        Book book;
        while (inFile >> book.bookNumber >> book.bookTitle >> book.department) {
            books.push_back(book);
        }
        inFile.close();
    }
    return books;
}


void updateMembersFile(const std::vector<Member>& members) {
    // Open the members file for writing
    std::ofstream outFile("members.txt");

    if (outFile.is_open()) {
        // Iterate through members and write data to the file
        for (const Member& member : members) {
            outFile << member.admissionNumber << ' ' << member.memberName << ' ' << member.CLASS;

            // Add information about borrowed books
            for (int borrowedBook : member.borrowedBooks) {
                outFile << ' ' << borrowedBook;
            }

            outFile << '\n';
        }

        // Close the file
        outFile.close();
    } else {
        // Handle error if file cannot be opened
        std::cerr << "Error updating members file. Unable to open the file." << std::endl;
    }
}

void updateBooksFile(const std::vector<Book>& books) {
    // Open the books file for writing
    std::ofstream outFile("books.txt");

    if (outFile.is_open()) {
        // Iterate through books and write data to the file
        for (const Book& book : books) {
            outFile << book.bookNumber << ' ' << book.bookTitle << ' ' << book.department;

            // Add information about borrowed status and due date
            if (book.borrowed) {
                outFile << ' ' << book.borrowerAdmissionNumber << ' ' << book.dueDate;
            }

            outFile << '\n';
        }

        // Close the file
        outFile.close();
    } else {
        // Handle error if file cannot be opened
        std::cerr << "Error updating books file. Unable to open the file." << std::endl;
    }
}



void searchMemberByAdmissionNumber(const vector<Member>& members, const vector<Book>& books) {
    string searchAdmissionNumber;
    cout << "Enter the admission number to search: ";
    cin >> searchAdmissionNumber;

    cout << "===============================" << endl;
    cout << "Search Results for Admission Number: " << searchAdmissionNumber << endl;
    cout << "===============================" << endl;

    bool found = false;

    for (const Member& member : members) {
        if (member.admissionNumber == searchAdmissionNumber) {
            // Member found
            cout << "Name: " << member.memberName << endl;
            cout << "Admission Number: " << member.admissionNumber << endl;
            cout << "Class: " << member.CLASS << endl;
            cout << "------------------------------" << endl;

            // Display borrowed books information
            if (!member.borrowedBooks.empty()) {
                cout << "Borrowed Books:" << endl;
                for (int bookNumber : member.borrowedBooks) {
                    const Book& book = findBookByNumber(books, bookNumber);
                    cout << "Book Number: " << book.bookNumber << " - " << book.bookTitle << " (Due Date: " << ctime(&book.dueDate) << ")" << endl;
                }
            } else {
                cout << "No books borrowed." << endl;
            }

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Member not found." << endl;
    }
}

void searchBooksByTitle(const vector<Book>& books) {
    string searchTitle;
    cout << "Enter the book title to search: ";
    cin.ignore(); // Ignore the newline character in the buffer
    getline(cin, searchTitle);

    cout << "===============================" << endl;
    cout << "Search Results for \"" << searchTitle << "\"" << endl;
    cout << "===============================" << endl;

    bool found = false;
    int totalAvailableBooks = 0;

    for (const Book& book : books) {
        // Case-insensitive search
        string lowerCaseTitle = book.bookTitle;
        transform(lowerCaseTitle.begin(), lowerCaseTitle.end(), lowerCaseTitle.begin(), ::tolower);
        if (lowerCaseTitle.find(searchTitle) != string::npos) {
            // Book title contains the search string

            if (!book.borrowed) {
                // Book is available
                totalAvailableBooks++;

                cout << "Title: " << book.bookTitle << endl;
                cout << "Book Number: " << book.bookNumber << endl;
                cout << "Department: " << book.department << endl;
                cout << "------------------------------" << endl;

                found = true;
            }
        }
    }

    if (found) {
        cout << "Total Available Books with Title \"" << searchTitle << "\": " << totalAvailableBooks << endl;
    } else {
        cout << "No matching books found." << endl;
    }
}

void borrowBook(vector<Book>& books, vector<Member>& members) {
    int bookNumber;
    string memberAdmissionNumber;

    cout << "Enter the book number to borrow: ";
    cin >> bookNumber;

    // Find the book in the library
    const Book& bookToBorrow = findBookByNumber(books, bookNumber);

    if (!bookToBorrow.borrowed) {
        // Book is available for borrowing, proceed with validation
        cout << "Enter your admission number: ";
        cin >> memberAdmissionNumber;

        // Check if the member is registered
        auto memberIt = find_if(members.begin(), members.end(), [memberAdmissionNumber](const Member& member) {
            return member.admissionNumber == memberAdmissionNumber;
        });

        if (memberIt != members.end()) {
            // Member is found, proceed with borrowing
            memberIt->borrowedBooks.push_back(bookNumber);

            // Update book information
            for (Book& book : books) {
                if (book.bookNumber == bookNumber) {
                    book.borrowed = true;
                    book.borrowerAdmissionNumber = memberAdmissionNumber;

                    // Set a due date (e.g., 14 days from now)
                    time_t now = time(nullptr);
                    book.dueDate = now + 14 * 24 * 60 * 60;  // 14 days in seconds

                    break;
                }
            }

            // Update the books file after modification
            updateBooksFile(books);
            // Update the members file after modification
            updateMembersFile(members);

            cout << "Book borrowed successfully!" << endl;
        } else {
            cout << "Invalid admission number. Please register as a library member first." << endl;
        }
    } else {
        cout << "This book is already borrowed." << endl;
    }
}

void returnBook(vector<Book>& books, vector<Member>& members) {
    int bookNumber;
    cout << "Enter the book number to return: ";
    cin >> bookNumber;

    for (Book& book : books) {
        if (book.bookNumber == bookNumber && book.borrowed) {
            book.borrowed = false;
            book.borrowerAdmissionNumber = "";
            time_t currentTime = time(nullptr);
            // Calculate fine if book is returned late
            double fine = 0.0;
            if (currentTime > book.dueDate) {
                // Calculate fine based on some criteria (e.g., per day fine)
                // Here, let's assume a fixed fine rate per day
                double fineRatePerDay = 1.0; // Example: $1 per day
                double secondsLate = difftime(currentTime, book.dueDate);
                int daysLate = static_cast<int>(secondsLate / (24 * 60 * 60)); // Convert seconds to days
                fine = fineRatePerDay * daysLate;
                cout << "You have returned the book late. Fine: $" << fixed << setprecision(2) << fine << endl;
            }
            // Update the member's borrowed books list
            for (Member& member : members) {
                auto it = find(member.borrowedBooks.begin(), member.borrowedBooks.end(), bookNumber);
                if (it != member.borrowedBooks.end()) {
                    member.borrowedBooks.erase(it);
                    break;
                }
            }

            // Update the books file
            updateBooksFile(books);
            // Update the members file
            updateMembersFile(members);

            cout << "Book returned successfully!" << endl;
            return;
        }
    }

    cout << "Book not found or not borrowed." << endl;
}


void generateBookBorrowingHistoryReport(const vector<Book>& books) {
    ofstream outFile("book_borrowing_history_report.txt");
    if (outFile.is_open()) {
        outFile << "Book Borrowing History Report:\n\n";
        for (const Book& book : books) {
            if (book.borrowed) {
                outFile << "Book Title: " << book.bookTitle << "\n";
                outFile << "Borrowed By: " << book.borrowedBy << "\n";
                outFile << "Due Date: " << ctime(&book.dueDate) << "\n\n";
            }
        }
        outFile.close();
        cout << "Book borrowing history report generated successfully." << endl;
    } else {
        cout << "Error generating book borrowing history report." << endl;
    }
}




void viewLibraryMembers(vector<Member>& members) {
    // Sort members based on admission numbers
    sort(members.begin(), members.end(), compareMembers);

    cout << "===============================" << endl;
    cout << "List of Library Members" << endl;
    cout << "===============================" << endl;

    for (const Member& member : members) {
        cout << "Name: " << member.memberName << endl;
        cout << "Admission Number: " << member.admissionNumber << endl;
        cout << "Class: " << member.CLASS << endl;
        cout << "------------------------------" << endl;
    }

    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

void newMember(vector<Member>& members) {
    Member newMember;
    cout << "Enter your name: ";
    cin >> newMember.memberName;
    cout << "Enter your admission number: ";
    cin >> newMember.admissionNumber;

    while (isAdmissionNumTaken(members, newMember.admissionNumber)) {
        cout << "Admission number already taken. Enter a different admission number: ";
        cin >> newMember.admissionNumber;
    }

    cout << "Enter the class of admission to the library: ";
    cin >> newMember.CLASS;

    members.push_back(newMember);

    ofstream outFile("members.txt", ios::app);
    if (outFile.is_open()) {
        outFile << newMember.admissionNumber << ' ' << newMember.memberName << ' ' << newMember.CLASS << '\n';
        outFile.close();
        cout << "Sign Up successful!" << endl;
    } else {
        cout << "Error saving user data to file." << endl;
    }
}
void editMemberInformation(vector<Member>& members) {
    string admissionNumber;
    cout << "Enter the admission number of the member to edit: ";
    cin >> admissionNumber;

    auto it = find_if(members.begin(), members.end(), [admissionNumber](const Member& member) {
        return member.admissionNumber == admissionNumber;
    });

    if (it != members.end()) {
        // Member found, allow editing
        cout << "Enter new member name: ";
        cin >> it->memberName;

        cout << "Enter new class: ";
        cin >> it->CLASS;

        cout << "Member information updated successfully!" << endl;
    } else {
        cout << "Member not found." << endl;
    }
}

void addNewBook(vector<Book>& books) {
    Book newBook;
    cout << "Enter the book title: ";
    cin.ignore(); // Ignore the newline character in the buffer
    getline(cin, newBook.bookTitle);

    cout << "Enter a unique book number: ";
    cin >> newBook.bookNumber;

    while (isBookNumberTaken(books, newBook.bookNumber)) {
        cout << "Book number already taken. Enter a different book number: ";
        cin >> newBook.bookNumber;
    }

    cout << "Enter the department of the book: ";
    cin.ignore(); // Ignore the newline character in the buffer
    getline(cin, newBook.department);

    books.push_back(newBook);

    ofstream outFile("books.txt", ios::app);
    if (outFile.is_open()) {
        outFile << newBook.bookNumber << ' ' << newBook.bookTitle << ' ' << newBook.department << '\n';
        outFile.close();
        cout << "Book added successfully!" << endl;
    } else {
        cout << "Error saving book data to file." << endl;
    }
}

void viewAllBooks(vector<Book>& books) {
    // Sort books based on book numbers
    sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
        return a.bookNumber < b.bookNumber;
    });

    cout << "===============================" << endl;
    cout << "List of All Books" << endl;
    cout << "===============================" << endl;

    for (const Book& book : books) {
        cout << "Title: " << book.bookTitle << endl;
        cout << "Book Number: " << book.bookNumber << endl;
        cout << "Department: " << book.department << endl;
        cout << "------------------------------" << endl;
    }

    cout << "Press Enter to continue...";
    cin.ignore(); // Ignore the newline character in the buffer
    cin.get();    // Wait for Enter key
}

void reserveBook(vector<Book>& books, const string& memberAdmissionNumber) {
    int bookNumber;
    cout << "Enter the book number to reserve: ";
    cin >> bookNumber;

    auto it = find_if(books.begin(), books.end(), [bookNumber](const Book& book) {
        return book.bookNumber == bookNumber && !book.borrowed;
    });

    if (it != books.end()) {
        // Book found and available for reservation
        it->borrowed = true;
        it->borrowerAdmissionNumber = memberAdmissionNumber;
        it->dueDate = 0; // Reset due date

        cout << "Book reserved successfully!" << endl;
    } else {
        cout << "Book not available for reservation." << endl;
    }
}


void deleteBook(vector<Book>& books, int bookNumber) {
    auto it = find_if(books.begin(), books.end(), [bookNumber](const Book& book) {
        return book.bookNumber == bookNumber;
    });

    if (it != books.end()) {
        books.erase(it);
        cout << "Book deleted successfully!" << endl;

        // Update the books file after deletion
        updateBooksFile(books);
    } else {
        cout << "Book not found. Deletion failed." << endl;
    }
}

void updateBookInfo(vector<Book>& books, int bookNumber) {
    auto it = find_if(books.begin(), books.end(), [bookNumber](const Book& book) {
        return book.bookNumber == bookNumber;
    });

    if (it != books.end()) {
        // Display the current information
        cout << "Current Book Information:" << endl;
        cout << "Title: " << it->bookTitle << endl;
        cout << "Department: " << it->department << endl;

        // Update book information
        cout << "Enter the new title (or press Enter to keep the current title): ";
        cin.ignore();
        getline(cin, it->bookTitle);

        cout << "Enter the new department (or press Enter to keep the current department): ";
        getline(cin, it->department);

        cout << "Book information updated successfully!" << endl;

        // Update the books file after modification
        updateBooksFile(books);
    } else {
        cout << "Book not found. Update failed." << endl;
    }
}
// Function to calculate the rating of a book based on borrowing numbers
double calculateBookRating(const vector<Book>& books, const string& targetTitle) {
    int totalBorrowedCount = 0;

    for (const Book& book : books) {
        if (book.bookTitle == targetTitle && book.borrowed) {
            totalBorrowedCount++;
        }
    }

    // You can customize the rating calculation based on your criteria
    // For example, you might consider the total number of times the book has been borrowed
    return static_cast<double>(totalBorrowedCount);
}


// Function to display the rating of a specific book
void displayBookRating(const vector<Book>& books) {
    string searchTitle;
    cout << "Enter the book title to see its rating: ";
    cin.ignore(); // Ignore the newline character in the buffer
    getline(cin, searchTitle);

    double rating = calculateBookRating(books, searchTitle);

    if (rating > 0) {
        cout << "===============================" << endl;
        cout << "Rating for Book: " << searchTitle << endl;
        cout << "===============================" << endl;
        cout << "Rating: " << fixed << setprecision(2) << rating << endl;
        cout << "Number of Borrowers: " << static_cast<int>(rating) << endl;
    } else {
        cout << "Book not found or has not been borrowed yet." << endl;
    }

    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}


void libraryUserManagement(vector<Member>& members) {
    int opt;
    while (true) {
        system("cls"); 
        cout << "\t\t\t\t\t===============================================================" << endl;
        cout << "\t\t\t\t\t********************LIBRARY USER MANAGEMENT********************" << endl;
        cout << "\t\t\t\t\t===============================================================" << endl;
        cout << "\t\t\t\t\t\t 1. Add a new library member." << endl;
        cout << "\t\t\t\t\t\t 2. View the list of all library members." << endl;
        cout << "\t\t\t\t\t\t 3. Edit member infomation"<<endl;
        cout << "\t\t\t\t\t\t 4. Back." << endl;
        cout << "\t\t\t\t\t\t 5. EXIT" << endl;
        cout << "Please enter the option you want to perform : " << endl;
        cin >> opt;

        switch (opt) {
            case 1:
                newMember(members);
                break;
            case 2:
                viewLibraryMembers(members);
                break;
          
            case 3:
                editMemberInformation(members); // Add this option
    
                return; // Return to the main menu
            case 4:
               updateMembersFile(members);
            break;
            
            case 5:
                exit(0); // Terminate the program
            default:
                cout << "Invalid option. Please try again." << endl;
        }
    }
}


void bookManagement(vector<Book>& books)
{
    int opt;
        cout << "\t\t\t\t\t===============================================================" << endl;
        cout << "\t\t\t\t\t********************BOOK MANAGEMENT SYSTEM*********************" << endl;
        cout << "\t\t\t\t\t===============================================================" << endl;  
        cout << "\t\t\t\t\t 1.Add new books. "<<endl;
        cout << "\t\t\t\t\t 2.Delete books from inventory. "<<endl;
        cout << "\t\t\t\t\t 3.Update book information. "<<endl;
        cout << "\t\t\t\t\t 4.Display a list of all available books. "<<endl;
        cout << "\t\t\t\t\t 5.Back. "<<endl;
        cout << "\t\t\t\t\t 6.Exit. "<<endl;
        cout << "\t\t\t\t\t Please enter the action you want to perform ."<<endl;
        cin >> opt;
        system("cls");
        switch(opt){
            case 1:
            addNewBook(books);
            break;  
            case 2:
            int deleteBookNumber;
                cout << "Enter the book number to delete: ";
                cin >> deleteBookNumber;
                deleteBook(books, deleteBookNumber);
                break;

            case 3:
             int updateBookNumber;
                cout << "Enter the book number to update: ";
                cin >> updateBookNumber;
                updateBookInfo(books, updateBookNumber);
                break;    
            case 4:
            viewAllBooks(books);
            break;
            case 5:
            updateBooksFile(books);
            return; 
            case 6:
             exit(0); // Terminate the program
            default:
             cout << "Invalid option. Please try again." << endl;

        }


        
}
void librarianMainMenu(vector<Member>& members, vector<Book>& books) {
    int opt;
    while (true) {
        system("cls"); 
        cout << "\t\t\t\t\t===============================================================" << endl;
        cout << "\t\t\t\t\t**********************LIBRARIAN MAIN MENU**********************" << endl;
        cout << "\t\t\t\t\t===============================================================" << endl;
        cout << "\t\t\t\t\t\t 1. Library user management." << endl;
        cout << "\t\t\t\t\t\t 2. Book management." << endl;
        cout << "\t\t\t\t\t\t 3. Borrow a book." << endl;
        cout << "\t\t\t\t\t\t 4. Return a book." << endl;
        cout << "\t\t\t\t\t\t 5. Search and sorting." << endl;
        cout << "\t\t\t\t\t\t 6. View book rating." << endl;
        cout << "\t\t\t\t\t\t 7. Reserve a book."<<endl;
        cout << "\t\t\t\t\t\t 8. Generate book borrowing report." <<endl;
        cout << "\t\t\t\t\t\t 9. Exit." << endl;
        cout << "Please enter your choice: ";
        cin >> opt;

        switch (opt) {
            case 1:
                libraryUserManagement(members);
                break;
            case 2:
                bookManagement(books);
                break;
            case 3:
                borrowBook(books, members);
                break;
            case 4:
                returnBook(books, members);
                break;
            case 5:
                // Provide the necessary arguments
                searchMemberByAdmissionNumber(members, books);
                searchBooksByTitle(books);
                break;
            case 6:
                displayBookRating(books);
                break;
           case 7:
    {
        string memberAdmissionNumber; 
        cout << "Enter member's admission number: "; 
        cin >> memberAdmissionNumber; 
        reserveBook(books, memberAdmissionNumber); 
        break;
    }


            case 8:
                    generateBookBorrowingHistoryReport(books);
                break;

            case 9:
                exit(0); // Terminate the program
            default:
                cout << "Invalid option. Please try again." << endl;
        }
    }
}



int main() {
   
    vector<User> users = loadUsersFromFile();
    vector<Member> members;
    vector<Book> books;
    int choice;

    while (true) {
        system("cls");
        cout << "\t\t\t\t\t===============================================================" << endl;
        cout << "\t\t\t\t\t************************WELCOME TO KNLS************************" << endl;
        cout << "\t\t\t\t\t===============================================================" << endl;
        cout << "\t\t\t\t\t\t 1. Sign Up." << endl;
        cout << "\t\t\t\t\t\t 2. Sign In." << endl;
        cout << "\t\t\t\t\t\t 3. Exit." << endl;
        cout << "\t\t\t\t\t\t\tPlease enter your choice : " << endl;
        cin >> choice;

        switch (choice) {
            case 1:
                signUp(users);
                break;
            case 2: {
                string username, password;
                cout << "Enter your username: ";
                cin >> username;
                cout << "Enter your password: ";
                cin >> password;

                if (signIn(users, username, password)) {
                    cout << "Sign-in successful!" << endl;
                    librarianMainMenu(members, books);
                } else {
                    cout << "Sign-in failed. Invalid credentials." << endl;
                }
                break;
            }
             case 3:
                // Save data before exiting
                updateMembersFile(members);
                updateBooksFile(books);
                cout << "Exiting program." << endl;
                return 0;
            default:
                cout << "Please choose a valid option" << endl;
            
        
        
        }
    }

     

    return 0;
}
