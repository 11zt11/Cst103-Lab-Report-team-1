#include "Library.h"
#include <stdio.h>

int main(void)
{
    struct Book books[MAX_BOOKS] = {0};
    struct Member members[MAX_MEMBERS] = {0};
    int book_count = load_sample_books(books);
    struct Session session = {0};
    int choice;

    while (1)
    {
        display_menu(books, book_count, members);
        while (1)
        {
            char end;
            printf("Enter your choice: ");
            int result = scanf("%4d", &choice);
            if (result == EOF)
            {
                choice = MENU_EXIT;
                break;
            }
            scanf("%*[ \t\r]");
            int tail = scanf("%c", &end);
            if (result == 1 && (tail == EOF || end == '\n') &&
                choice >= MENU_EXIT && choice <= MENU_PAY_FINE)
                break;
            if (tail == 1 && end != '\n')
            {
                scanf("%*[^\n]");
                scanf("%*1[\n]");
            }
            printf("Enter a whole number from %d to %d.\n", MENU_EXIT, MENU_PAY_FINE);
        }
        if (choice == MENU_EXIT)
            break;

        switch (choice)
        {
            case MENU_ADD_BOOK:
                if (add_book(books, &book_count))
                    session.books_added++;
                break;
            case MENU_REGISTER_MEMBER:
                if (register_new_member(members))
                    session.members_registered++;
                break;
            case MENU_DISPLAY_BOOKS:
                display_all_books(books, book_count);
                break;
            case MENU_SEARCH_BOOK:
                search_books(books, book_count);
                break;
            case MENU_BORROW_BOOK:
                if (borrow_book(members, books, book_count))
                    session.books_borrowed++;
                break;
            case MENU_RETURN_BOOK:
                if (return_book(books, book_count, members, MAX_MEMBERS))
                    session.books_returned++;
                break;
            case MENU_VIEW_MEMBER:
                view_member_details(books, book_count, members, MAX_MEMBERS);
                break;
            case MENU_PAY_FINE:
                session.collected_cents += pay_fine(members, MAX_MEMBERS);
                break;
        }
    }

    display_exit_message(session);
    return 0;
}
