# Library Management System

A console-based Library Management System developed in C using a **Singly Linked List** to manage book records and track book transactions.

The project provides basic library operations such as adding, displaying, searching, issuing, returning, and sorting books. It also calculates overdue fines based on the borrowing period.

## Features

- **Add Book:** Add new books with a unique Book ID, title, and author.
- **Display Books:** Display all available and issued books.
- **Search Book:** Find a book using its unique ID.
- **Issue Book:** Issue an available book and record its issue date.
- **Return Book:** Return an issued book and calculate the applicable fine.
- **Fine Calculation:** A fine of ₹5 per day is charged after the first 7 days.
- **Sort Books:** Sort book records in ascending order according to Book ID.
- **Duplicate ID Prevention:** Prevents adding books with an existing ID.

## Technologies Used

- **Language:** C
- **Data Structure:** Singly Linked List
- **Memory Management:** Dynamic Memory Allocation (`malloc`, `free`)
- **Libraries:**
  - `stdio.h` – Input and output operations
  - `stdlib.h` – Dynamic memory allocation
  - `string.h` – String manipulation
  - `time.h` – Date and time operations

## Project Structure

```text
library man sys/
│
├── library_finebookmanag.c
├── .gitignore
└── README.md
```

## How to Compile and Run

### 1. Clone the repository

```bash
git clone https://github.com/sainitanishq12344-stack/library_finebookmanag.git
```

### 2. Navigate to the project directory

```bash
cd library_finebookmanag
```

### 3. Compile the program

Using GCC:

```bash
gcc library_finebookmanag.c -o library
```

### 4. Run the program

On Windows PowerShell:

```powershell
./library.exe
```

On Linux:

```bash
./library
```

## Fine Calculation

The system provides a basic fine calculation mechanism.

- Borrowing period: 7 days
- Fine: ₹5 per additional day

**Formula:**

```text
Fine = (Days Borrowed - 7) × 5
```

If the borrowing period is 7 days or less, no fine is charged.

## Concepts Implemented

This project demonstrates practical implementation of:

1. Structures in C
2. Singly Linked Lists
3. Pointers and Dynamic Memory Allocation
4. Functions and Modular Programming
5. String Handling
6. Date and Time Handling
7. Searching and Sorting Algorithms
8. Conditional Statements and Loops

## Current Limitations

- Book records are currently stored in memory and are not saved permanently.
- Book information is lost when the program exits.
- The system does not maintain individual borrower information.
- Fine calculation uses elapsed time rather than a dedicated calendar-based due date.

## Future Improvements

- Implement file handling for permanent book storage.
- Add borrower information and transaction records.
- Introduce automatic due-date calculation.
- Improve input validation and error handling.
- Add more sorting and searching options.
- Generate detailed borrowing and fine reports.

## Author

**Tanishq Saini**

GitHub: [sainitanishq12344-stack](https://github.com/sainitanishq12344-stack)

---

