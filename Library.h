#ifndef CAMPUS_LIBRARY_H
#define CAMPUS_LIBRARY_H

#define MAX_BOOKS 100
#define MAX_MEMBERS 50
#define MAX_BORROW 3
#define LOAN_DAYS 14
#define FINE_PER_DAY 0.50
#define MIN_KEEP_DAYS 1
#define MAX_KEEP_DAYS 365
#define MIN_COPIES 1
#define MAX_COPIES 10

#define BOOK_ID_SIZE 16
#define MEMBER_ID_SIZE 16
#define TITLE_SIZE 100
#define AUTHOR_SIZE 80
#define MEMBER_NAME_SIZE 80

// declaring structures

struct Book
{
    char id[BOOK_ID_SIZE];
    char title[TITLE_SIZE];
    char author[AUTHOR_SIZE];
    int total_copies;
    int available_copies;
};

struct Member
{
    char id[MEMBER_ID_SIZE];
    char name[MEMBER_NAME_SIZE];
    char borrowed_book_ids[MAX_BORROW][BOOK_ID_SIZE];
    int borrowed_count;
    double outstanding_fine;
};

struct Session
{
    int books_added;
    int members_registered;
    int books_borrowed;
    int books_returned;
    long collected_cents;
};

enum MenuChoice
{
    MENU_EXIT = 0,
    MENU_ADD_BOOK = 1,
    MENU_REGISTER_MEMBER = 2,
    MENU_DISPLAY_BOOKS = 3,
    MENU_SEARCH_BOOK = 4,
    MENU_BORROW_BOOK = 5,
    MENU_RETURN_BOOK = 6,
    MENU_VIEW_MEMBER = 7,
    MENU_PAY_FINE = 8
};

// declaring prototypes

int load_sample_books(struct Book books[]);
void display_menu(const struct Book books[], int book_count,
                  const struct Member members[]);
void display_exit_message(struct Session session);

int add_book(struct Book books[], int *book_count);
int register_new_member(struct Member members[]);
void display_all_books(const struct Book books[], int book_count);
void search_books(const struct Book books[], int book_count);
int borrow_book(struct Member members[], struct Book books[], int book_count);
int return_book(struct Book books[], int book_count, struct Member members[],
                 int member_count);
void view_member_details(const struct Book books[], int book_count,
                         const struct Member members[], int member_count);
long pay_fine(struct Member members[], int member_count);

int check_extra_input(void);
int read_id(char prompt[], char id[]);

int find_book_by_id(const struct Book books[], int count, const char *id);
int find_member_by_id(const struct Member members[], int count, const char *id);

void print_book_table_header(void);
void print_book_row(const struct Book book);
void print_borrowed_books(const struct Member member, const struct Book books[],
                          int book_count);

#endif
