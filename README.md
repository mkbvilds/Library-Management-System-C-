# Library Management System (C++)

A console library management program for a librarian, written in C++ as a
university project.

## Features

- Librarian sign-up and sign-in
- Members: add, edit, list, and search by admission number
- Books: add, edit, delete, list all, and search by title
- Borrow, return and reserve books, with a fine of $1 a day for late returns
- Book ratings
- A borrowing history report written to `book_borrowing_history_report.txt`
- Data is kept in `users.txt`, `members.txt` and `books.txt`

## Build and run

```sh
g++ -std=c++17 -o librarymanagementsystem librarymanagementsystem.cpp
./librarymanagementsystem
```

Tested with clang++ on macOS. The screen is cleared with `cls`, which only
works on Windows.

## Limitations

Passwords are stored in plain text in `users.txt`. This is a learning
project, not for real use.
