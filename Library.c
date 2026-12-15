#include "Library.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define INPUT_LINE_SIZE 80
#define BACK_TO_MENU_KEY "1"

static int read_line(const char prompt[], char text[], int size)
{
    while (1)
    {
        int length = 0;
        int too_long = 0;
        printf("%s", prompt);
        int ch = getchar();

        while (ch != '\n' && ch != EOF)
        {
            if (length < size - 1)
                text[length++] = ch;
            else
                too_long = 1;
            ch = getchar();
        }
        text[length] = '\0';

        if (ch == EOF && length == 0)
            return 0;

        int i = 0;
        while (text[i] == ' ' || text[i] == '\t' || text[i] == '\r')
            i++;

        if (too_long)
            printf("Input is too long.\n");
        else if (text[i] == '\0')
            printf("Please enter a value.\n");
        else
            return 1;
    }
}

static int read_int(const char prompt[], int min, int max, int *result)
{
    char line[INPUT_LINE_SIZE];
    while (read_line(prompt, line, sizeof line))
    {
        int i = 0;
        int value = 0;
        while (line[i] == ' ' || line[i] == '\t')
            i++;
        if (line[i] == '+')
            i++;

        int start = i;
        while (line[i] >= '0' && line[i] <= '9')
        {
            value = value * 10 + (line[i] - '0');
            i++;
            if (value > max)
                break;
        }

        int digits = i - start;
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')
            i++;
        if (digits > 0 && line[i] == '\0' && value >= min && value <= max)
        {
            *result = value;
            return 1;
        }
        printf("Enter a whole number from %d to %d.\n", min, max);
    }
    return 0;
}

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

#define SCREEN_WIDTH 54
#define TABLE_WIDTH 79

static void print_line(char symbol, int width)
{
    for (int i = 0; i < width; i++)
        printf("%c", symbol);
    printf("\n");
}

static void display_heading(const char title[], int width)
{
    int padding = (width - (int)strlen(title)) / 2;
    printf("\n");
    print_line('=', width);
    printf("%*s%s\n", padding, "", title);
    print_line('=', width);
}

void display_menu(const struct Book books[], int book_count,
                  const struct Member members[])
{
    display_heading("CAMPUS LIBRARY BORROWING SYSTEM", SCREEN_WIDTH);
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
    print_line('-', SCREEN_WIDTH);
    printf("  1. Add New Book\n");
    printf("  2. Register New Member\n");
    printf("  3. Display All Books\n");
    printf("  4. Search Book\n");
    printf("  5. Borrow Book\n");
    printf("  6. Return Book\n");
    printf("  7. View Member Details\n");
    printf("  8. Pay Fine\n");
    printf("  0. Exit\n");
    print_line('-', SCREEN_WIDTH);
}

int read_menu_choice(int *choice)
{
    return read_int("Enter your choice: ", MENU_EXIT, MENU_PAY_FINE, choice);
}

void display_exit_message(struct Session session)
{
    display_heading("SESSION SUMMARY", SCREEN_WIDTH);
    printf("  Books added             %8d\n", session.books_added);
    printf("  Members registered      %8d\n", session.members_registered);
    printf("  Books borrowed          %8d\n", session.books_borrowed);
    printf("  Books returned          %8d\n", session.books_returned);
    printf("  Fines collected         RM %ld.%02ld\n",
           session.collected_cents / 100, session.collected_cents % 100);
    print_line('-', SCREEN_WIDTH);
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

static int select_member(const struct Member members[], int count)
{
    char id[MEMBER_ID_SIZE];
    if (!read_line("Member ID        : ", id, sizeof id))
        return -1;

    int index = find_member_by_id(members, count, id);
    if (index == -1)
        printf("Member not found.\n");
    return index;
}

int add_book(struct Book books[], int *book_count)
{
    display_heading("ADD NEW BOOK", SCREEN_WIDTH);
    struct Book book = {0};

    if (*book_count >= MAX_BOOKS)
    {
        printf("Book storage is full.\n");
        return 0;
    }
    if (!read_line("Book ID          : ", book.id, sizeof book.id))
        return 0;
    if (strcmp(book.id, BACK_TO_MENU_KEY) == 0)
    {
        printf("Book ID " BACK_TO_MENU_KEY " is reserved for returning to the menu.\n");
        return 0;
    }
    if (find_book_by_id(books, *book_count, book.id) != -1)
    {
        printf("Duplicate Book ID.\n");
        return 0;
    }
    if (!read_line("Title            : ", book.title, sizeof book.title) ||
        !read_line("Author           : ", book.author, sizeof book.author) ||
        !read_int("Copies (1-10)    : ", MIN_COPIES, MAX_COPIES,
                  &book.total_copies))
        return 0;

    book.available_copies = book.total_copies;
    books[*book_count] = book;
    (*book_count)++;
    printf("\nBook successfully added!\n");
    return 1;
}

int register_new_member(struct Member members[])
{
    display_heading("REGISTER NEW MEMBER", SCREEN_WIDTH);
    printf("Enter " BACK_TO_MENU_KEY " at an ID prompt to return to the menu.\n\n");
    int free_slot = 0;
    while (free_slot < MAX_MEMBERS && members[free_slot].id[0] != '\0')
        free_slot++;

    if (free_slot == MAX_MEMBERS)
    {
        printf("Member storage is full.\n");
        return 0;
    }

    struct Member member = {0};

    while (read_line("Member ID        : ",
                     member.id, sizeof member.id))
    {
        if (strcmp(member.id, BACK_TO_MENU_KEY) == 0)
            return 0;

        if (find_member_by_id(members, MAX_MEMBERS, member.id) != -1)
        {
            printf("ID already exists.\n");
            continue;
        }

        if (!read_line("Member name      : ", member.name,
                       sizeof member.name))
            return 0;

        members[free_slot] = member;
        printf("\nMember registered successfully!\n");
        return 1;
    }
    return 0;
}

void print_book_table_header(void)
{
    printf("%-7s  %-39s  %-21s  %6s\n", "ID", "Title", "Author", "Avail");
    print_line('-', TABLE_WIDTH);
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
    display_heading("LIST OF ALL BOOKS", TABLE_WIDTH);
    print_book_table_header();
    for (int i = 0; i < book_count; i++)
        print_book_row(books[i]);
    print_line('-', TABLE_WIDTH);
    printf("Total Books: %d\n", book_count);
}

static void lowercase(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = tolower((unsigned char)text[i]);
}

void search_books(const struct Book books[], int book_count)
{
    display_heading("SEARCH BOOK", SCREEN_WIDTH);
    int choice;
    int found = 0;
    char query[TITLE_SIZE];

    printf("  1. Book ID\n  2. Title keyword\n");
    print_line('-', SCREEN_WIDTH);
    if (!read_int("Search option    : ", 1, 2, &choice))
        return;
    const char *prompt = choice == 1 ? "Book ID          : " : "Title keyword    : ";
    if (!read_line(prompt, query, sizeof query))
        return;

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
                display_heading("SEARCH RESULTS", TABLE_WIDTH);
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
        print_line('-', TABLE_WIDTH);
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
    display_heading("BORROW BOOK", SCREEN_WIDTH);
    printf("Enter " BACK_TO_MENU_KEY " at an ID prompt to return to the menu.\n\n");
    char member_id[MEMBER_ID_SIZE];
    int member_index;

    while (1)
    {
        if (!read_line("Member ID        : ",
                       member_id, sizeof member_id) ||
            strcmp(member_id, BACK_TO_MENU_KEY) == 0)
            return 0;

        member_index = find_member_by_id(members, MAX_MEMBERS, member_id);
        if (member_index == -1)
        {
            printf("No member found with the member ID. Please try again.\n");
            continue;
        }

        printf("Member name      : %s\n", members[member_index].name);
        print_loan_status(members[member_index]);
        if (members[member_index].outstanding_fine > 0)
        {
            printf("Please pay the outstanding fine before borrowing.\n");
            continue;
        }
        if (members[member_index].borrowed_count == MAX_BORROW)
        {
            printf("Borrow limit reached.\n");
            continue;
        }
        break;
    }

    char book_id[BOOK_ID_SIZE];

    while (read_line("Book ID          : ",
                     book_id, sizeof book_id))
    {
        if (strcmp(book_id, BACK_TO_MENU_KEY) == 0)
            return 0;

        int book_index = find_book_by_id(books, book_count, book_id);
        if (book_index == -1)
        {
            printf("No book found with the book ID. Please try again.\n");
            continue;
        }

        if (books[book_index].available_copies <= 0)
        {
            printf("No available copies of \"%s\".\n", books[book_index].title);
            return 0;
        }

        for (int i = 0; i < members[member_index].borrowed_count; i++)
        {
            if (strcmp(book_id, members[member_index].borrowed_book_ids[i]) == 0)
            {
                printf("You already borrowed this book.\n");
                return 0;
            }
        }

        int slot = members[member_index].borrowed_count;
        strcpy(members[member_index].borrowed_book_ids[slot], books[book_index].id);
        books[book_index].available_copies--;
        members[member_index].borrowed_count++;
        print_line('-', SCREEN_WIDTH);
        printf("Book borrowed successfully.\nTitle            : %s\nLoan period      : %d days\n",
               books[book_index].title, LOAN_DAYS);
        return 1;
    }
    return 0;
}

void print_borrowed_books(const struct Member member,
                          const struct Book books[], int book_count)
{
    print_line('-', SCREEN_WIDTH);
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
    display_heading("RETURN BOOK", SCREEN_WIDTH);
    int selection;
    int days;
    int member_index = select_member(members, member_count);
    if (member_index == -1)
        return 0;

    printf("Member name      : %s\n", members[member_index].name);
    print_borrowed_books(members[member_index], books, book_count);
    if (members[member_index].borrowed_count == 0)
        return 0;
    if (!read_int("\nBook number      : ", 1, members[member_index].borrowed_count,
                  &selection) ||
        !read_int("Days kept (1-365): ", MIN_KEEP_DAYS,
                  MAX_KEEP_DAYS, &days))
        return 0;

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
    display_heading("RETURN RECEIPT", SCREEN_WIDTH);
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
    print_line('-', SCREEN_WIDTH);
    printf("Loan period      : %d days\n", LOAN_DAYS);
    printf("Days kept        : %d\n", days);
    printf("Days overdue     : %d\n", late_days);
    printf("Daily fine       : RM %.2f\n", FINE_PER_DAY);
    print_line('-', SCREEN_WIDTH);
    printf("Previous balance : RM %.2f\n", previous);
    printf("Fine charged     : RM %.2f\n", fine);
    printf("Outstanding fine : RM %.2f\n", members[member_index].outstanding_fine);
    print_line('=', SCREEN_WIDTH);
    return 1;
}

void view_member_details(const struct Book books[], int book_count,
                         const struct Member members[], int member_count)
{
    display_heading("MEMBER DETAILS", SCREEN_WIDTH);
    int index = select_member(members, member_count);
    if (index == -1)
        return;
    printf("Member name      : %s\n", members[index].name);
    print_borrowed_books(members[index], books, book_count);
    print_line('-', SCREEN_WIDTH);
    print_loan_status(members[index]);
    printf("Outstanding fine : RM %.2f\n", members[index].outstanding_fine);
    if (members[index].outstanding_fine > 0)
        printf("Pay the outstanding fine before borrowing again.\n");
}

static long payment_in_cents(const char line[])
{
    long amount = 0;
    int i = 0;
    while (line[i] == ' ' || line[i] == '\t')
        i++;

    int start = i;
    while (line[i] >= '0' && line[i] <= '9')
    {
        if (i - start >= 6)
            return 0;
        amount = amount * 10 + (line[i] - '0');
        i++;
    }
    amount = amount * 100;

    if (line[i] == '.')
    {
        i++;
        if (line[i] < '0' || line[i] > '9')
            return 0;
        amount += (line[i] - '0') * 10;
        i++;
        if (line[i] >= '0' && line[i] <= '9')
        {
            amount += line[i] - '0';
            i++;
        }
    }

    while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')
        i++;
    if (line[i] != '\0')
        return 0;
    return amount;
}

long pay_fine(struct Member members[], int member_count)
{
    display_heading("PAY FINE", SCREEN_WIDTH);
    char line[INPUT_LINE_SIZE];
    int index = select_member(members, member_count);
    if (index == -1)
        return 0;

    long balance = (long)(members[index].outstanding_fine * 100 + 0.5);
    printf("Outstanding fine : RM %.2f\n", members[index].outstanding_fine);
    if (balance == 0)
        return 0;

    while (read_line("Payment amount   : RM ", line, sizeof line))
    {
        long payment = payment_in_cents(line);
        if (payment == 0)
            printf("Enter a positive amount with at most two decimal places.\n");
        else if (payment > balance)
            printf("Invalid amount. Payment cannot exceed RM %.2f.\n",
                   members[index].outstanding_fine);
        else
        {
            members[index].outstanding_fine = (balance - payment) / 100.0;
            print_line('-', SCREEN_WIDTH);
            printf("Payment received.\nOutstanding fine : RM %.2f\n",
                   members[index].outstanding_fine);
            return payment;
        }
    }
    return 0;
}
