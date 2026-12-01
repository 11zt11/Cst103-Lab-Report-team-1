# Campus Library Borrowing System 

## 1. File structure

| File | Purpose |
|------|---------|
| `library.h` | Interface: structs, enums, macros, function prototypes |
| `library.c` | Implementation of all operations |
| `main.c` | Menu-driven interactive entry point |
> Note: the coursework asks for a single `.c` file in the zip. Decide as a group whether to keep this 3-file layout or merge into one file before submission.

## 2. Group members

| Name   | Student ID | Job |
|------—-|------------|-----|
| Marwah | CST2609202 |     |
| Yasser | CST2609207 |     |
| Chen   | CST2609006 |     |
| Li     | CST2609028 |     |
| Tao    | ACC2509038 |     |

---

## 3. Code style

### 3.1 Brace placement

1.
```c
if (x > 0) {
    do_something();
} else {
    do_other();
}
```

2.
```c
if (x > 0)
{
    do_something();
}
else
{
    do_other();
}
```

3.
```c
if (x > 0)
  {
    do_something();
  }
```

### 3.2 Indentation
```c
/* Use 4 spaces; never mix tabs and spaces */
int add(int a, int b)
{
    int result = a + b;
    return result;
}
```

### 3.3 Spaces and operators
```c
/* Recommended: spaces around operators, none after the function name */
int total = count + 1;
if (price > 0 && year < 2026) {
    ...
}

int total=count+1;
if( price>0 ){
    ...
}
```

### 3.4 Comments
```c
// ......

/* ...... */

/*
......
*/
```

### 3.5 Other conventions

- Keep each function under ~50 lines; split it if longer
- Declare variables where they are used (C99), not all at the top
- Use `strncpy` and add `'\0'` manually instead of bare `strcpy` (avoid overflow)
- Use named constants (`MAX_BOOKS`, `MAX_MEMBERS`, `MAX_BORROW`, `LOAN_DAYS`, `FINE_PER_DAY`) instead of magic numbers
- Input validation is required, including non-numeric input where a number is expected

---

## 4. Naming conventions

> Not settled either. The following are all common in C projects - choose one and use it consistently.

### 4.1 snake_case (most common in C)
```c
int find_book_by_id(const Book books[], int count, const char *id);
int max_books = 100;
Book new_book;
```

### 4.2 camelCase
```c
int findBookById(const Book books[], int count, const char *id);
int maxBooks = 100;
Book newBook;
```

### 4.3 PascalCase (often used for type names)
```c
typedef struct BookNode { ... } BookNode;
int FindBookById(...);
```

### 4.4 Hungarian notation (prefix encodes the type)
```c
int nCount;        /* n = int */
char *szTitle;     /* sz = null-terminated string */
float fFine;       /* f = float */
Book *pBook;       /* p = pointer */
```

### 4.5 Constants and macros (UPPERCASE_WITH_UNDERSCORES, universal)
```c
#define MAX_BOOKS 20
#define MAX_MEMBERS 10
#define MAX_BORROW 3
#define LOAN_DAYS 14
#define FINE_PER_DAY 0.50
```

---

## 5. Flowcharts

### 5.1 Main menu flow

```
                   +-----------------------------+
                   |        Program start        |
                   +--------------+--------------+
                                  v
                   +-----------------------------+
                   |  Pre-load >=5 sample books  |
                   +--------------+--------------+
                                  v
     +------------------------------------------------------+
     |                  Print main menu                     |<--------------+
     | 1 Add New Book      2 Register New Member            |               |
     | 3 Display All Books 4 Search Book                    |               |
     | 5 Borrow Book       6 Return Book                    |               |
     | 7 View Member Details 8 Pay Fine   0 Exit            |               |
     +-----------------------+------------------------------+               |
                             v                                              |
                   +-----------------------------+                          |
                   | Read & validate choice     |                          |
                   +--------------+--------------+                          |
                                  v                                         |
                   +-----------------------------+                          |
                   |        switch(choice)       |                          |
                   +--------------+--------------+                          |
      +--------+--------+--------+--------+--------+--------+                |
      1        2        3        4        5        6      ...               |
      v        v        v        v        v        v                        |
     +------------------------------------------------------+               |
     |        Execute the selected operation                 |               |
     +-----------------------+------------------------------+               |
                             v                                              |
                   +-----------------------------+                          |
                   |        choice == 0 ?        |--- No -------------------+
                   +--------------+--------------+
                                  | Yes
                                  v
                   +-----------------------------+
                   |  Print closing message      |
                   |       Program ends          |
                   +-----------------------------+
```

### 5.2 Borrow Book flow (all 4 conditions)

```
              Input Member ID and Book ID
                         |
                         v
              +---------------------------+
              | Member ID exists?         |-- No --> "Member not found"
              +------------+--------------+
                           | Yes
                           v
              +---------------------------+
              | Book ID exists?           |-- No --> "Book not found"
              +------------+--------------+
                           | Yes
                           v
              +---------------------------+
              | available copies > 0 ?    |-- No --> "No copies available"
              +------------+--------------+
                           | Yes
                           v
              +---------------------------+
              | borrowed books < 3 ?      |-- No --> "Borrow limit reached"
              +------------+--------------+
                           | Yes
                           v
              +---------------------------+
              | outstanding fine == 0 ?   |-- No --> "Pay fine first"
              +------------+--------------+
                           | Yes
                           v
              +---------------------------+
              | same book not borrowed ?  |-- No --> "Already borrowed this book"
              +------------+--------------+
                           | Yes
                           v
       Add book ID to member's borrowed list
       available copies--
       Print "Successfully borrowed. Loan period: 14 days"
                           |
                           v
                         End
```

### 5.3 Return Book flow (fine calculation)

```
                    Input Member ID
                           |
                           v
              +---------------------------+
              | Member ID exists?         |-- No --> "Member not found"
              +------------+--------------+
                           | Yes
                           v
       Show the member's borrowed books (numbered list)
                           |
                           v
              +---------------------------+
              | Select book number        |
              +------------+--------------+
                           v
              +---------------------------+
              | Enter days kept (1-365)   |
              +------------+--------------+
                           v
              +---------------------------+
              |        days > 14 ?        |
              +-------+-----------+-------+
                      | Yes       | No
                      v           v
        fine = (days-14) * 0.50   fine = 0
                      |           |
                      +-----+-----+
                            v
       Add fine to member's outstanding fine
       Remove book from member's borrowed list
       available copies++
       Print days late / fine charged / outstanding fine
                            |
                            v
                          End
```

### 5.4 Add New Book flow

```
       Input Book ID, Title, Author, number of copies
                           |
                           v
              +---------------------------+
              | Book storage full?        |-- Yes --> "Book storage full"
              +------------+--------------+
                           | No
                           v
              +---------------------------+
              | Duplicate Book ID?        |-- Yes --> "Duplicate Book ID"
              +------------+--------------+
                           | No
                           v
              +---------------------------+
              | copies between 1 and 10 ? |-- No --> "Copies must be 1-10"
              +------------+--------------+
                           | Yes
                           v
       Add book (total = available = copies)
       Print "Book successfully added"
```

### 5.5 Pay Fine flow

```
                    Input Member ID
                           |
                           v
              +---------------------------+
              | Member ID exists?         |-- No --> "Member not found"
              +------------+--------------+
                           | Yes
                           v
       Display outstanding fine
                           |
                           v
              +---------------------------+
              | Enter payment amount (RM) |
              +------------+--------------+
                           v
              +---------------------------+
              | amount > 0 and <= fine ?  |-- No --> "Invalid amount"
              +------------+--------------+
                           | Yes
                           v
       fine -= payment
       Print "Payment received. Outstanding fine: RM X.XX"
```

---

## 6. Build and submission
```bash
gcc -Wall -Wextra -c library.c
gcc -Wall -o libtest library.c main.c
```

Submission checklist:
- One `.zip` via Moodle, named `GroupNo_CST103_LabReport.zip`
- Report (cover page, introduction, features, flowcharts, function breakdown with author names, test plan of 10+ cases with 5+ invalid/boundary, debugging log of 3+ bugs, screenshots, ethics reflection, team contribution, marking rubric)
- `.c` source file
- Due 26 December 2026
