#include "Library.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>


int load_sample_books(struct Book books[])
{
    const struct Book samples[] = {
        {"B1001", "The Book of C", "Dhingra", 3, 3},
        {"B1002", "C Pocket Primer", "Campesato", 1, 1},
        {"B1003", "C Programming Absolute Beginner's Guide", "Perry", 2, 2},
        {"B1004", "C Programming: A Modern Approach", "King", 2, 2},
        {"B1005", "The C Programming Language", "Kernighan and Ritchie", 4, 4}
    };
    int count = (int)(sizeof samples / sizeof samples[0]);
    for (int i = 0; i < count; i++)
        books[i] = samples[i];
    return count;
}

void display_menu(const struct Book books[], int book_count,
                  const struct Member members[])
{
    printf("\n");
    printf("======================================================\n");
    printf("           CAMPUS LIBRARY BORROWING SYSTEM\n");
    printf("======================================================\n");
    int available = 0;
    int on_loan = 0;
    int registered = 0;

    for (int i = 0; i < book_count; i++)
        available += books[i].available_copies;

    for (int i = 0; i < MAX_MEMBERS; i++)
    {
        if (members[i].id[0] != '\0')
            registered++;
        on_loan += members[i].borrowed_count;
    }

    printf("  Titles       Members       On loan       Available\n");
    printf("  %6d       %7d       %7d       %9d\n",
           book_count, registered, on_loan, available);
    printf("------------------------------------------------------\n");
    printf("  1. Add New Book\n");
    printf("  2. Register New Member\n");
    printf("  3. Display All Books\n");
    printf("  4. Search Book\n");
    printf("  5. Borrow Book\n");
    printf("  6. Return Book\n");
    printf("  7. View Member Details\n");
    printf("  8. Pay Fine\n");
    printf("  0. Exit\n");
    printf("------------------------------------------------------\n");
}

void display_exit_message(struct Session session)
{
    printf("\n");
    printf("======================================================\n");
    printf("                   SESSION SUMMARY\n");
    printf("======================================================\n");
    printf("  Books added             %8d\n", session.books_added);
    printf("  Members registered      %8d\n", session.members_registered);
    printf("  Books borrowed          %8d\n", session.books_borrowed);
    printf("  Books returned          %8d\n", session.books_returned);
    printf("  Fines collected         RM %ld.%02ld\n",
           session.collected_cents / 100, session.collected_cents % 100);
    printf("------------------------------------------------------\n");
    printf("\nThank you for using Campus Library Borrowing System.\nGoodbye!\n");
}

int find_book_by_id(const struct Book books[], int count, const char *id)
{
    for (int i = 0; i < count; i++)
        if (strcmp(books[i].id, id) == 0)
            return i;
    return -1;
}

int find_member_by_id(const struct Member members[], int count, const char *id)
{
    for (int i = 0; i < count; i++)
        if (strcmp(members[i].id, id) == 0)
            return i;
    return -1;
}

int add_book(struct Book books[], int *book_count)
{
    printf("\n");
    printf("======================================================\n");
    printf("                     ADD NEW BOOK\n");
    printf("======================================================\n");
    struct Book book = {0};

    if (*book_count >= MAX_BOOKS)
    {
        printf("Book storage is full.\n");
        return 0;
    }
    while (1)
    {
        char ch;
        int extra = 0;
        printf("Book ID          : ");
        if (scanf("%15s", book.id) != 1)
            return 0;
        while (scanf("%c", &ch) == 1 && ch != '\n')
        {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                extra = 1;
        }
        if (extra == 0)
            break;
        printf("Input is too long or contains spaces.\n");
    }
    if (strcmp(book.id, "1") == 0)
    {
        printf("Book ID 1 is reserved for returning to the menu.\n");
        return 0;
    }
    if (find_book_by_id(books, *book_count, book.id) != -1)
    {
        printf("Duplicate Book ID.\n");
        return 0;
    }
    while (1)
    {
        char ch;
        int length = 0;
        int too_long = 0;
        printf("Title            : ");
        if (scanf(" %c", &ch) != 1)
            return 0;
        while (ch != '\n')
        {
            if (length < TITLE_SIZE - 1)
            {
                book.title[length] = ch;
                length++;
            }
            else
                too_long = 1;
            if (scanf("%c", &ch) != 1)
                break;
        }
        book.title[length] = '\0';
        if (too_long == 0)
            break;
        printf("Input is too long.\n");
    }

    while (1)
    {
        char ch;
        int length = 0;
        int too_long = 0;
        printf("Author           : ");
        if (scanf(" %c", &ch) != 1)
            return 0;
        while (ch != '\n')
        {
            if (length < AUTHOR_SIZE - 1)
            {
                book.author[length] = ch;
                length++;
            }
            else
                too_long = 1;
            if (scanf("%c", &ch) != 1)
                break;
        }
        book.author[length] = '\0';
        if (too_long == 0)
            break;
        printf("Input is too long.\n");
    }

    while (1)
    {
        char end;
        printf("Copies (1-10)    : ");
        int result = scanf("%4d", &book.total_copies);
        if (result == EOF)
            return 0;
        int extra = 0;
        while (scanf("%c", &end) == 1 && end != '\n')
        {
            if (end != ' ' && end != '\t' && end != '\r')
                extra = 1;
        }
        if (result == 1 && extra == 0 &&
            book.total_copies >= MIN_COPIES && book.total_copies <= MAX_COPIES)
            break;
        printf("Enter a whole number from %d to %d.\n", MIN_COPIES, MAX_COPIES);
    }

    book.available_copies = book.total_copies;
    books[*book_count] = book;
    (*book_count)++;
    printf("\nBook successfully added!\n");
    return 1;
}

int register_new_member(struct Member members[])
{
    printf("\n");
    printf("======================================================\n");
    printf("                 REGISTER NEW MEMBER\n");
    printf("======================================================\n");
    printf("Enter 1 at an ID prompt to return to the menu.\n\n");
    while (1)
    {
        if (members[MAX_MEMBERS - 1].id[0] == 0)
        {
            char temp[MEMBER_ID_SIZE];
            int index = -1, valid = 1;

            while (1)
            {
                char ch;
                int extra = 0;
                printf("Member ID        : ");
                if (scanf("%15s", temp) != 1)
                    return 0;
                while (scanf("%c", &ch) == 1 && ch != '\n')
                {
                    if (ch != ' ' && ch != '\t' && ch != '\r')
                        extra = 1;
                }
                if (extra == 0)
                    break;
                printf("Input is too long or contains spaces.\n");
            }

            if (strcmp(temp, "1") == 0)
            {
                return 0;
            }

            for (int i = 0; i < MAX_MEMBERS; i++)
            {
                if (strcmp(temp, members[i].id) == 0)
                {
                    printf("ID already exists.\n");
                    valid = 0;
                    break;
                }
                if (members[i].id[0] == 0)
                {
                    index = i;
                    break;
                }
            }

            if (valid == 0)
            {
                continue;
            }

            while (1)
            {
                char ch;
                int length = 0;
                int too_long = 0;
                printf("Member name      : ");
                if (scanf(" %c", &ch) != 1)
                    return 0;
                while (ch != '\n')
                {
                    if (length < MEMBER_NAME_SIZE - 1)
                    {
                        members[index].name[length] = ch;
                        length++;
                    }
                    else
                        too_long = 1;
                    if (scanf("%c", &ch) != 1)
                        break;
                }
                members[index].name[length] = '\0';
                if (too_long == 0)
                    break;
                printf("Input is too long.\n");
            }

            strcpy(members[index].id, temp);
            printf("\nMember registered successfully!\n");
            return 1;
        }
        else
        {
            printf("Member storage is full.\n");
            return 0;
        }
    }
}

void print_book_table_header(void)
{
    printf("%-7s  %-39s  %-21s  %6s\n", "ID", "Title", "Author", "Avail");
    printf("-------------------------------------------------------------------------------\n");
}

static int wrap_column(const char text[], int start, char line[], int width)
{
    int length = 0;
    while (length < width && text[start + length] != '\0')
        length++;

    if (text[start + length] != '\0')
    {
        int space = length;
        while (space > 0 && text[start + space] != ' ')
            space--;
        if (space > 0)
            length = space;
    }

    for (int i = 0; i < length; i++)
        line[i] = text[start + i];
    line[length] = '\0';

    start += length;
    while (text[start] == ' ')
        start++;
    return start;
}

void print_book_row(const struct Book book)
{
    char title[40];
    char author[22];
    int title_pos = 0;
    int author_pos = 0;
    int first_line = 1;

    if (strlen(book.id) > 7)
        printf("%s\n", book.id);

    do
    {
        title_pos = wrap_column(book.title, title_pos, title, 39);
        author_pos = wrap_column(book.author, author_pos, author, 21);
        if (first_line)
        {
            const char *id = strlen(book.id) > 7 ? "" : book.id;
            printf("%-7s  %-39s  %-21s  %3d/%-2d\n", id, title, author,
                   book.available_copies, book.total_copies);
            first_line = 0;
        }
        else
            printf("%9s%-39s  %s\n", "", title, author);
    } while (book.title[title_pos] != '\0' || book.author[author_pos] != '\0');
}

void display_all_books(const struct Book books[], int book_count)
{
    printf("\n");
    printf("===============================================================================\n");
    printf("                               LIST OF ALL BOOKS\n");
    printf("===============================================================================\n");
    print_book_table_header();
    for (int i = 0; i < book_count; i++)
        print_book_row(books[i]);
    printf("-------------------------------------------------------------------------------\n");
    printf("Total Books: %d\n", book_count);
}

static void lowercase(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = tolower((unsigned char)text[i]);
}

void search_books(const struct Book books[], int book_count)
{
    printf("\n");
    printf("======================================================\n");
    printf("                     SEARCH BOOK\n");
    printf("======================================================\n");
    int choice;
    int found = 0;
    char query[TITLE_SIZE];

    printf("  1. Book ID\n  2. Title keyword\n");
    printf("------------------------------------------------------\n");
    while (1)
    {
        char end;
        printf("Search option    : ");
        int result = scanf("%4d", &choice);
        if (result == EOF)
            return;
        int extra = 0;
        while (scanf("%c", &end) == 1 && end != '\n')
        {
            if (end != ' ' && end != '\t' && end != '\r')
                extra = 1;
        }
        if (result == 1 && extra == 0 &&
            choice >= 1 && choice <= 2)
            break;
        printf("Enter a whole number from %d to %d.\n", 1, 2);
    }
    const char *prompt = choice == 1 ? "Book ID          : " : "Title keyword    : ";
    while (1)
    {
        char ch;
        int length = 0;
        int too_long = 0;
        printf("%s", prompt);
        if (scanf(" %c", &ch) != 1)
            return;
        while (ch != '\n')
        {
            if (length < TITLE_SIZE - 1)
            {
                query[length] = ch;
                length++;
            }
            else
                too_long = 1;
            if (scanf("%c", &ch) != 1)
                break;
        }
        query[length] = '\0';
        if (too_long == 0)
            break;
        printf("Input is too long.\n");
    }

    if (choice == 2)
        lowercase(query);

    for (int i = 0; i < book_count; i++)
    {
        int match;
        if (choice == 1)
            match = strcmp(books[i].id, query) == 0;
        else
        {
            char title[TITLE_SIZE];
            strcpy(title, books[i].title);
            lowercase(title);
            match = strstr(title, query) != NULL;
        }

        if (match)
        {
            if (found == 0)
            {
                printf("\n");
                printf("===============================================================================\n");
                printf("                                SEARCH RESULTS\n");
                printf("===============================================================================\n");
                print_book_table_header();
            }
            print_book_row(books[i]);
            found++;
        }
    }
    if (found == 0)
        printf("No book found.\n");
    else
    {
        printf("-------------------------------------------------------------------------------\n");
        printf("%d book(s) found.\n", found);
    }
}

static void print_loan_status(const struct Member member)
{
    printf("Borrowing limit  : [");
    for (int i = 0; i < MAX_BORROW; i++)
        printf("%c", i < member.borrowed_count ? '#' : '-');
    printf("] %d/%d\n", member.borrowed_count, MAX_BORROW);

    printf("Account status   : ");
    if (member.outstanding_fine > 0)
        printf("SUSPENDED\n");
    else if (member.borrowed_count >= MAX_BORROW)
        printf("LIMIT REACHED\n");
    else
        printf("ACTIVE\n");
}

int borrow_book(struct Member members[], struct Book books[], int book_count)
{
    printf("\n");
    printf("======================================================\n");
    printf("                     BORROW BOOK\n");
    printf("======================================================\n");
    printf("Enter 1 at an ID prompt to return to the menu.\n\n");
    char member_check[MEMBER_ID_SIZE];
    char temp_books[BOOK_ID_SIZE];
    int books_borrowed = 0, index = -1;

    while (1)
    {
        int match = 0, fines = 0;

        while (1)
        {
            char ch;
            int extra = 0;
            printf("Member ID        : ");
            if (scanf("%15s", member_check) != 1)
                return 0;
            while (scanf("%c", &ch) == 1 && ch != '\n')
            {
                if (ch != ' ' && ch != '\t' && ch != '\r')
                    extra = 1;
            }
            if (extra == 0)
                break;
            printf("Input is too long or contains spaces.\n");
        }

        if (strcmp(member_check, "1") == 0)
        {
            return 0;
        }

        for (int i = 0; i < MAX_MEMBERS; i++)
        {
            if (strcmp(member_check, members[i].id) == 0)
            {
                match = 1;
                books_borrowed = 0;
                index = i;

                int j = 0;
                while (j < MAX_BORROW && members[i].borrowed_book_ids[j][0] != 0)
                {
                    books_borrowed++;
                    j++;
                }

                printf("Member name      : %s\n", members[i].name);
                print_loan_status(members[i]);

                if (members[i].outstanding_fine > 0)
                {
                    fines = 1;
                }

                break;
            }
        }

        if (match == 0)
        {
            printf("No member found with the member ID. Please try again.\n");
            continue;
        }

        if (fines == 1)
        {
            printf("Please pay the outstanding fine before borrowing.\n");
            continue;
        }

        if (books_borrowed == MAX_BORROW)
        {
            printf("Borrow limit reached.\n");
            continue;
        }
        break;
    }

    while (1)
    {
        int match = 0, valid = 1, number = -1;

        while (1)
        {
            char ch;
            int extra = 0;
            printf("Book ID          : ");
            if (scanf("%15s", temp_books) != 1)
                return 0;
            while (scanf("%c", &ch) == 1 && ch != '\n')
            {
                if (ch != ' ' && ch != '\t' && ch != '\r')
                    extra = 1;
            }
            if (extra == 0)
                break;
            printf("Input is too long or contains spaces.\n");
        }

        if (strcmp(temp_books, "1") == 0)
        {
            return 0;
        }

        for (int i = 0; i < book_count; i++)
        {
            if (strcmp(temp_books, books[i].id) == 0)
            {
                match = 1;
                number = i;

                if (books[i].available_copies <= 0)
                {
                    printf("No available copies of \"%s\".\n", books[i].title);
                    valid = 0;
                    break;
                }
                break;
            }
        }

        if (valid == 0)
            return 0;

        for (int i = 0; i < MAX_BORROW; i++)
        {
            if (strcmp(temp_books, members[index].borrowed_book_ids[i]) == 0)
            {
                printf("You already borrowed this book.\n");
                valid = 0;
            }
        }

        if (match == 0)
        {
            printf("No book found with the book ID. Please try again.\n");
            continue;
        }

        if (valid == 1)
        {
            for (int i = 0; i < MAX_BORROW; i++)
            {
                if (members[index].borrowed_book_ids[i][0] == 0)
                {
                    strcpy(members[index].borrowed_book_ids[i], temp_books);
                    members[index].borrowed_count++;
                    books[number].available_copies--;
                    printf("------------------------------------------------------\n");
                    printf("Book borrowed successfully.\nTitle            : %s\n",
                           books[number].title);
                    printf("Loan period      : %d days\n", LOAN_DAYS);
                    return 1;
                }
            }
        }
        return 0;
    }
}

void print_borrowed_books(const struct Member member,
                          const struct Book books[], int book_count)
{
    printf("------------------------------------------------------\n");
    printf("Borrowed Books:\n");
    if (member.borrowed_count == 0)
        printf("  None\n");
    for (int i = 0; i < member.borrowed_count; i++)
    {
        const char *id = member.borrowed_book_ids[i];
        int index = find_book_by_id(books, book_count, id);
        const char *title = index == -1 ? "(title unavailable)" : books[index].title;
        char part[34];
        int pos = wrap_column(title, 0, part, 33);
        printf(" %d. %-15s  %s\n", i + 1, id, part);
        while (title[pos] != '\0')
        {
            pos = wrap_column(title, pos, part, 33);
            printf("%21s%s\n", "", part);
        }
    }
}

static void remove_borrowed_book(struct Member members[], int member_index,
                                 int position)
{
    int last = members[member_index].borrowed_count - 1;
    for (int i = position; i < last; i++)
    {
        strcpy(members[member_index].borrowed_book_ids[i],
               members[member_index].borrowed_book_ids[i + 1]);
    }
    members[member_index].borrowed_book_ids[last][0] = '\0';
    members[member_index].borrowed_count--;
}

int return_book(struct Book books[], int book_count, struct Member members[],
                 int member_count)
{
    printf("\n");
    printf("======================================================\n");
    printf("                     RETURN BOOK\n");
    printf("======================================================\n");
    int selection;
    int days;
    char member_id[MEMBER_ID_SIZE];
    while (1)
    {
        char ch;
        int extra = 0;
        printf("Member ID        : ");
        if (scanf("%15s", member_id) != 1)
            return 0;
        while (scanf("%c", &ch) == 1 && ch != '\n')
        {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                extra = 1;
        }
        if (extra == 0)
            break;
        printf("Input is too long or contains spaces.\n");
    }

    int member_index = find_member_by_id(members, member_count, member_id);
    if (member_index == -1)
    {
        printf("Member not found.\n");
        return 0;
    }

    printf("Member name      : %s\n", members[member_index].name);
    print_borrowed_books(members[member_index], books, book_count);
    if (members[member_index].borrowed_count == 0)
        return 0;
    while (1)
    {
        char end;
        printf("\nBook number      : ");
        int result = scanf("%4d", &selection);
        if (result == EOF)
            return 0;
        int extra = 0;
        while (scanf("%c", &end) == 1 && end != '\n')
        {
            if (end != ' ' && end != '\t' && end != '\r')
                extra = 1;
        }
        if (result == 1 && extra == 0 &&
            selection >= 1 && selection <= members[member_index].borrowed_count)
            break;
        printf("Enter a whole number from %d to %d.\n", 1, members[member_index].borrowed_count);
    }

    while (1)
    {
        char end;
        printf("Days kept (1-365): ");
        int result = scanf("%4d", &days);
        if (result == EOF)
            return 0;
        int extra = 0;
        while (scanf("%c", &end) == 1 && end != '\n')
        {
            if (end != ' ' && end != '\t' && end != '\r')
                extra = 1;
        }
        if (result == 1 && extra == 0 &&
            days >= MIN_KEEP_DAYS && days <= MAX_KEEP_DAYS)
            break;
        printf("Enter a whole number from %d to %d.\n", MIN_KEEP_DAYS, MAX_KEEP_DAYS);
    }

    int position = selection - 1;
    int book_index = find_book_by_id(books, book_count,
                                    members[member_index].borrowed_book_ids[position]);
    if (book_index == -1)
    {
        printf("Book record not found.\n");
        return 0;
    }

    int late_days = days > LOAN_DAYS ? days - LOAN_DAYS : 0;
    double fine = late_days * FINE_PER_DAY;
    double previous = members[member_index].outstanding_fine;
    members[member_index].outstanding_fine += fine;
    remove_borrowed_book(members, member_index, position);
    books[book_index].available_copies++;
    printf("\n");
    printf("======================================================\n");
    printf("                    RETURN RECEIPT\n");
    printf("======================================================\n");
    printf("Member ID        : %s\n", members[member_index].id);
    printf("Book ID          : %s\n", books[book_index].id);
    char title[36];
    int pos = wrap_column(books[book_index].title, 0, title, 35);
    printf("Title            : %s\n", title);
    while (books[book_index].title[pos] != '\0')
    {
        pos = wrap_column(books[book_index].title, pos, title, 35);
        printf("%19s%s\n", "", title);
    }
    printf("------------------------------------------------------\n");
    printf("Loan period      : %d days\n", LOAN_DAYS);
    printf("Days kept        : %d\n", days);
    printf("Days overdue     : %d\n", late_days);
    printf("Daily fine       : RM %.2f\n", FINE_PER_DAY);
    printf("------------------------------------------------------\n");
    printf("Previous balance : RM %.2f\n", previous);
    printf("Fine charged     : RM %.2f\n", fine);
    printf("Outstanding fine : RM %.2f\n", members[member_index].outstanding_fine);
    printf("======================================================\n");
    return 1;
}

void view_member_details(const struct Book books[], int book_count,
                         const struct Member members[], int member_count)
{
    printf("\n");
    printf("======================================================\n");
    printf("                    MEMBER DETAILS\n");
    printf("======================================================\n");
    char member_id[MEMBER_ID_SIZE];
    while (1)
    {
        char ch;
        int extra = 0;
        printf("Member ID        : ");
        if (scanf("%15s", member_id) != 1)
            return;
        while (scanf("%c", &ch) == 1 && ch != '\n')
        {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                extra = 1;
        }
        if (extra == 0)
            break;
        printf("Input is too long or contains spaces.\n");
    }

    int index = find_member_by_id(members, member_count, member_id);
    if (index == -1)
    {
        printf("Member not found.\n");
        return;
    }
    printf("Member name      : %s\n", members[index].name);
    print_borrowed_books(members[index], books, book_count);
    printf("------------------------------------------------------\n");
    print_loan_status(members[index]);
    printf("Outstanding fine : RM %.2f\n", members[index].outstanding_fine);
    if (members[index].outstanding_fine > 0)
        printf("Pay the outstanding fine before borrowing again.\n");
}

long pay_fine(struct Member members[], int member_count)
{
    printf("\n");
    printf("======================================================\n");
    printf("                       PAY FINE\n");
    printf("======================================================\n");
    char member_id[MEMBER_ID_SIZE];
    while (1)
    {
        char ch;
        int extra = 0;
        printf("Member ID        : ");
        if (scanf("%15s", member_id) != 1)
            return 0;
        while (scanf("%c", &ch) == 1 && ch != '\n')
        {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                extra = 1;
        }
        if (extra == 0)
            break;
        printf("Input is too long or contains spaces.\n");
    }

    int index = find_member_by_id(members, member_count, member_id);
    if (index == -1)
    {
        printf("Member not found.\n");
        return 0;
    }

    long balance = (long)(members[index].outstanding_fine * 100 + 0.5);
    printf("Outstanding fine : RM %.2f\n", members[index].outstanding_fine);
    if (balance == 0)
        return 0;

    while (1)
    {
        double amount;
        char end;
        printf("Payment amount   : RM ");
        int result = scanf("%10lf", &amount);
        if (result == EOF)
            return 0;
        int extra = 0;
        while (scanf("%c", &end) == 1 && end != '\n')
        {
            if (end != ' ' && end != '\t' && end != '\r')
                extra = 1;
        }

        if (result != 1 || extra == 1 || !(amount > 0))
        {
            printf("Enter a positive amount with at most two decimal places.\n");
            continue;
        }
        if (amount > balance / 100.0)
        {
            printf("Invalid amount. Payment cannot exceed RM %.2f.\n",
                   members[index].outstanding_fine);
            continue;
        }

        long payment = (long)(amount * 100 + 0.5);
        if (payment == 0 || amount * 100 < payment - 0.000001 ||
            amount * 100 > payment + 0.000001)
        {
            printf("Enter a positive amount with at most two decimal places.\n");
            continue;
        }

        members[index].outstanding_fine = (balance - payment) / 100.0;
        printf("------------------------------------------------------\n");
        printf("Payment received.\nOutstanding fine : RM %.2f\n",
               members[index].outstanding_fine);
        return payment;
    }
}
