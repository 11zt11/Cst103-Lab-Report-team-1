/*
 * l.h - Campus Library Borrowing System
 * Interface module: constants, record typedefs and screen function declarations.
 *
 * Screen functions written by: <YOUR_NAME> (<STUDENT_ID>)
 *
 * NOTE: This header contains DECLARATIONS ONLY (no function bodies).
 *       Both main.c and l.c include this file.
 */
#ifndef Library_H
#define Library_H

#include <stdio.h>
#include <string.h>

/* -------------------- Symbolic constants -------------------- */
#define MAX_BOOKS        100
#define MAX_MEMBERS       50
#define MAX_BORROW         3
#define LOAN_DAYS         14
#define FINE_PER_DAY    0.50
#define MIN_KEEP_DAYS      1
#define MAX_KEEP_DAYS    365
#define MIN_COPIES         1
#define MAX_COPIES        10

#define ID_LENGTH         12
#define TITLE_LENGTH      60
#define NAME_LENGTH       40

/* ------------------------ Typedefs -------------------------- */
typedef struct {
    char book_ID[ID_LENGTH];
    char title[TITLE_LENGTH];
    char author[NAME_LENGTH];
    int  total_copies;
    int  available_copies;
} Book;

typedef struct {
    char   member_ID[ID_LENGTH];
    char   name[NAME_LENGTH];
    char   borrowed_IDs[MAX_BORROW][ID_LENGTH];
    int    borrowed_count;
    double fine;
} Member;

/* ---------- DISPLAY ---------- */
void print_Menu(void);
void add_Book_Screen(Book books[], int *book_Count);
void register_Member_Screen(Member members[], int *member_Count);
void display_All_Books(Book books[], int book_Count);
void search_Book_Screen(Book books[], int book_Count);
void borrow_Book_Screen(Member members[], int member_Count, Book books[], int book_Count);
void return_Book_Screen(Member members[], int member_Count, Book books[], int book_Count);
void view_Member_Details(Member members[], int member_Count, Book books[], int book_Count);
void pay_Fine_Screen(Member members[], int member_Count);
void exit_Screen(void);

/* Shared input helper - main.c uses this to read the menu choice */
int readInt(const char *prompt, int min, int max);

#endif
