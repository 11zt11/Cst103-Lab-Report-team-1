#include "Library.h"

/* e.g.
int add(int , int);   <- do not need
......
int add(int a, int b)
{
    return a + b;
}
*/

/* Yasser */
struct member_records
{
    int id;
    char name[50];
    int borrowed_id[3]; // Array to store IDs of borrowed books
    float outstanding_fine; 
};

struct book_records
{
    int id;
    char title[100];
    char author[50];
    int total_copies;
    int available_copies;
};

void register_new_member(struct member_records member)
{
    // Implementation for registering a new  TODO
}

void borrow_book(struct member_records member, struct book_records book)
{
    // Implementation for borrowing a book  TODO
}
