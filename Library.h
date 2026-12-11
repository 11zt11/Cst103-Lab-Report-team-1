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
void add_book_screen(Book books[], int *book_count);
void register_member_screen(Member members[], int *member_count);
void display_all_books(Book books[], int book_count);
void search_book_screen(Book books[], int book_count);
void borrow_book_screen(Member members[], int member_count, Book books[], int book_count);
void return_book_screen(Member members[], int member_count, Book books[], int book_count);
void view_member_details(Member members[], int member_count, Book books[], int book_count);
void pay_fine_screen(Member members[], int member_count);
void exit_screen(void);

/* Shared input helper - main.c uses this to read the menu choice */
int readInt(const char *prompt, int min, int max);

#endif
