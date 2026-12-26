#include "Library.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

// Tao Zirui - ACC2509038
int load_sample_books(struct Book books[])
{
    // loading 5 sample books and returns how many 
    const struct Book samples[] = {
        {"B1001", "The Book of C", "Dhingra", 3, 3},
        {"B1002", "C Pocket Primer", "Campesato", 1, 1},
        {"B1003", "C Programming Absolute Beginner's Guide", "Perry", 2, 2},
        {"B1004", "C Programming: A Modern Approach", "King", 2, 2},
        {"B1005", "The C Programming Language", "Kernighan and Ritchie", 4, 4}
    };
    // Sample book count calculated from the array to prevent an incorrect total
    int count = sizeof(samples) / sizeof(samples[0]);
    for (int i = 0; i < count; i++)
        books[i] = samples[i];
    return count;
}

// Marwah Altahan - CST2609202
void display_menu(const struct Book books[], int book_count,
                  const struct Member members[])
{
    //displays main menu and displays current totals
    printf("\n");
    printf("======================================================\n");
    printf("           CAMPUS LIBRARY BORROWING SYSTEM\n");
    printf("======================================================\n");
    int available = 0;
    int on_loan = 0;
    int registered = 0;

    // totals calculated from current arrays to prevent outdated numbers
    for (int i = 0; i < book_count; i++)
        available += books[i].available_copies;

    for (int i = 0; i < MAX_MEMBERS; i++)
    {
        if (members[i].id[0] != '\0')
            registered++;
        on_loan += members[i].borrowed_count;
    }

    // Only displaying summary counts for titles, members, on loan, and available for privacy, other used variables are kept private.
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

// Tao Zirui - ACC2509038
void display_exit_message(struct Session session)
{
    // prints session totals and thank you message
    printf("\n");
    printf("======================================================\n");
    printf("                   SESSION SUMMARY\n");
    printf("======================================================\n");
    // Only displaying session totals for privacy; individual member records are not shown
    printf("  Books added             %8d\n", session.books_added);
    printf("  Members registered      %8d\n", session.members_registered);
    printf("  Books borrowed          %8d\n", session.books_borrowed);
    printf("  Books returned          %8d\n", session.books_returned);
    // Total fines collected calculated in RM and sen to prevent rounding errors in the display
    printf("  Fines collected         RM %ld.%02ld\n",
           session.collected_cents / 100, session.collected_cents % 100);
    printf("------------------------------------------------------\n");
    printf("\nThank you for using Campus Library Borrowing System.\nGoodbye!\n");
}

// Tao Zirui - ACC2509038
int find_book_by_id(const struct Book books[], int count, const char *id)
{
    // returns the book's index position or returns -1 if not found.
    // Book ID checked to prevent using the wrong book record
    for (int i = 0; i < count; i++)
        if (strcmp(books[i].id, id) == 0)
            return i;
    return -1;
}

// Tao Zirui - ACC2509038
int find_member_by_id(const struct Member members[], int count, const char *id)
{
    // returns the members's index position or returns -1 if not found.
    // Member ID checked to prevent using the wrong member record
    for (int i = 0; i < count; i++)
        if (strcmp(members[i].id, id) == 0)
            return i;
    return -1;
}

// Tao Zirui - ACC2509038
int check_extra_input(void)
{
    // disgards leftover characters and returns 1 if extra input is typed
    char ch;
    int extra = 0;

    while (scanf("%c", &ch) == 1 && ch != '\n')
    {
        // Extra input validated to prevent accepting invalid characters
        if (ch != ' ' && ch != '\t' && ch != '\r')
            extra = 1;
    }
    return extra;
}

// Tao Zirui - ACC2509038
int read_id(char prompt[], char id[])
{
    // keeps reprompting until an id fits in 15 chars with no space, and returns 0 if end of while is reached
    while (1)
    {
        // Clear prompting for ID input
        printf("%s", prompt);
        // ID length limited to prevent writing outside the array
        if (scanf("%15s", id) != 1)
            return 0;
        // Remaining input validated to prevent accepting incomplete IDs
        if (check_extra_input() == 0)
            return 1;
        // Invalid ID error displayed to update user
        printf("Input is too long or contains spaces.\n");
    }
}

// Li Junyang - CST2609028
int add_book(struct Book books[], int *book_count)
{
    printf("\n");
    printf("======================================================\n");
    printf("                     ADD NEW BOOK\n");
    printf("======================================================\n");
    struct Book book = {0};

   // Book storage validated to prevent exceeding MAX_BOOKS capacity
    if (*book_count >= MAX_BOOKS)
    {
        // Book storage full error displayed to update user
        printf("Book storage is full.\n");
        return 0;
    }
    // Clear prompting for book ID input and run ID validity check
    if (read_id("Book ID          : ", book.id) == 0)
        return 0;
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
        // Clear prompting for copies input
        printf("Copies (1-10)    : ");
        int result = scanf("%d", &book.total_copies);
        if (result == EOF)
            return 0;
        int extra = check_extra_input();
        if (result == 1 && extra == 0 &&
            book.total_copies >= MIN_COPIES && book.total_copies <= MAX_COPIES)
            break;
        // Invalid copies error displayed to update user
        printf("Enter a whole number from %d to %d.\n", MIN_COPIES, MAX_COPIES);
    }
// Operation of setting available copies calculated to prevent false stock
    book.available_copies = book.total_copies;
    books[*book_count] = book;
    (*book_count)++;
    // Book added success message displayed to update user
    printf("\nBook successfully added!\n");
    return 1;
}

// Yasser B M Ghannam - CST2609207

int register_new_member(struct Member members[])
{
    // finds the first empty slot and checks for if ID is unique or not then saves a new member
    printf("\n");
    printf("======================================================\n");
    printf("                 REGISTER NEW MEMBER\n");
    printf("======================================================\n");
    // Clear prompting for escape number input to allow user to exit early
    printf("Enter 1 at an ID prompt to return to the menu.\n\n");
    while (1)
    {
        if (members[MAX_MEMBERS - 1].id[0] == 0)
        {
            char temp[MEMBER_ID_SIZE];
            int index = -1, valid = 1;

            // Clear prompting for member ID input and run ID validity check
            int status = read_id("Member ID        : ", temp);
        
            // runs checks and returns corresponding values
            if (status == 0)
            {
                // return 0 in case of spaces or input too long to prevent spaces or overflow
                return 0;
            }

            if (strcmp(temp, "1") == 0)
            {
                // return 0 in case user chooses to exit to prevent endless loop
                return 0;
            }

            // checks if ID already exists, or if it is an empty slot
            for (int i = 0; i < MAX_MEMBERS; i++)
            {
                // existing member ID validated to prevent duplicate entry
                if (strcmp(temp, members[i].id) == 0)
                {
                    // ID already exists error displayed to update user, and sets valid to zero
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

            // skips iteration if valid equals to zero
            if (valid == 0)
            {
                continue;
            }

            // Tao Zirui - ACC2509038
            while (1)
            {
                // Member name length validated to prevent overflow
                char leftover;
                int length = 0;
                int too_long = 0;
                // Clear prompting for member name input
                printf("Member name      : ");
                if (scanf(" %c", &leftover) != 1)
                    return 0;
                while (leftover != '\n')
                {
                    if (length < MEMBER_NAME_SIZE - 1)
                    {
                        members[index].name[length] = leftover;
                        length++;
                    }
                    else
                        too_long = 1;
                    if (scanf("%c", &leftover) != 1)
                        break;
                }
                members[index].name[length] = '\0';
                if (too_long == 0)
                    break;
                // Input too long error displayed to update user
                printf("Input is too long.\n");
            }

            strcpy(members[index].id, temp);
            // Successful member registeration success message displayed to update user
            printf("\nMember registered successfully!\n");
            return 1;
        }
        else
        {
            // Full member storage error displayed to update user
            printf("Member storage is full.\n");
            return 0;
        }
    }
}

// Tao Zirui - ACC2509038

void print_book_table_header(void)
{
    // prints the header for book table
    printf("%-7s  %-39s  %-21s  %6s\n", "ID", "Title", "Author", "Avail");
    printf("-------------------------------------------------------------------------------\n");
}

// Tao Zirui - ACC2509038
void print_book_row(const struct Book book)
{
    // prints rows for book table
    // Only displaying book details and stock; member records are not shown
    printf("%-7s  %-39s  %-21s  %3d/%-2d\n",
           book.id, book.title, book.author,
           book.available_copies, book.total_copies);
}

// Tao Zirui - ACC2509038

void display_all_books(const struct Book books[], int book_count)
{
    // displays the book list for user
    printf("\n");
    printf("===============================================================================\n");
    printf("                               LIST OF ALL BOOKS\n");
    printf("===============================================================================\n");
    print_book_table_header();
    // Only displaying stored book records to prevent showing empty array entries
    for (int i = 0; i < book_count; i++)
        print_book_row(books[i]);
    printf("-------------------------------------------------------------------------------\n");
    printf("Total Books: %d\n", book_count);
}

// Tao Zirui - ACC2509038
void lowercase(char text[])
{
    // converts all input to lowercase for search to work
    // Letters converted to lowercase to prevent case differences from affecting the search
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = tolower(text[i]);
}

// Chen Zhigu - CST2609006

void search_books(const struct Book books[], int book_count)
{
    // searches book by either id or title input
    printf("\n");
    printf("======================================================\n");
    printf("                     SEARCH BOOK\n");
    printf("======================================================\n");
    int choice;
    int found = 0;
    char query[TITLE_SIZE];

    // Search option menu displayed before prompting
    printf("  1. Book ID\n  2. Title keyword\n");
    printf("------------------------------------------------------\n");
    // Loop repeated until a valid search option is entered
    while (1)
    {
        printf("Search option    : ");
        int result = scanf("%d", &choice);
        // Returns in case of end of input to prevent further processing
        if (result == EOF)
            return;
        // Extra characters validated to prevent invalid input
        int extra = check_extra_input();
        if (result == 1 && extra == 0 &&
            choice >= 1 && choice <= 2)
            break;
        printf("Enter a whole number from %d to %d.\n", 1, 2);
    }
    const char *prompt;
    if (choice == 1)
        prompt = "Book ID          : ";
    else
        prompt = "Title keyword    : ";
    // Loop repeated until a query that fits the buffer is entered
    
    while (1)
    {
        char ch;
        int length = 0;
        int too_long = 0;
        printf("%s", prompt);
        // Returns in case of end of input to prevent further processing
        if (scanf(" %c", &ch) != 1)
            return;
        // Characters read one by one until newline is reached
        while (ch != '\n')
        {
            if (length < TITLE_SIZE - 1)
            {
                query[length] = ch;
                length++;
            }
            else
                too_long = 1;    
            // Excess characters flagged instead of stored
            if (scanf("%c", &ch) != 1)
                break;
        }
        query[length] = '\0';     
        // Null terminator appended to complete the string
        if (too_long == 0)
            break;
        printf("Input is too long.\n");
        // Error displayed to update user
    }

    if (choice == 2)
        lowercase(query);
    // Keyword converted to lowercase for case-insensitive matching
    // Every book record examined from index 0 until book_count is reached
    for (int i = 0; i < book_count; i++)
    {
        int match = 0;
        if (choice == 1)
        {
            if (strcmp(books[i].id, query) == 0)
                match = 1;
        }
        else
        {
            char title[TITLE_SIZE];
            // Temporary copy created so the original title stays unchanged
            strcpy(title, books[i].title);
            lowercase(title);
            // Copy converted to lowercase before comparison
            // Title copy searched for the keyword using strstr
            if (strstr(title, query) != NULL)
                match = 1;
        }

        // prints result table if book is found
        // Table header printed only once before the first matching row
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
        // Error displayed to update user
    else
    {
        printf("-------------------------------------------------------------------------------\n");
        printf("%d book(s) found.\n", found);
        // Total number of matches displayed
    }
}

// Tao Zirui - ACC2509038
void print_loan_status(const struct Member member)
{
    // shows account status and borrow limit
    // Only displaying borrowing count and account status here for privacy
    printf("Borrowing limit  : [");
    for (int i = 0; i < MAX_BORROW; i++)
        if (i < member.borrowed_count)
            printf("#");
        else
            printf("-");

    printf("] %d/%d\n", member.borrowed_count, MAX_BORROW);

    printf("Account status   : ");
    // Outstanding fine and borrowing limit checked to show the correct account status
    if (member.outstanding_fine > 0)
        printf("SUSPENDED\n");
    else if (member.borrowed_count >= MAX_BORROW)
        printf("LIMIT REACHED\n");
    else
        printf("ACTIVE\n");
}

// Yasser B M Ghannam - CST2609207

int borrow_book(struct Member members[], struct Book books[], int book_count)
{
    // checks if member and book are eligible, if yes then records the loan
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

        // Clear prompting for member ID input and run ID validity check
        int status = read_id("Member ID        : ", member_check);
        
        if (status == 0)
        {
            // return 0 in case of spaces or input too long to prevent spaces or overflow
            return 0;
        }

        if (strcmp(member_check, "1") == 0)
        {
            // return 0 in case user chooses to exit to prevent endless loop
            return 0;
        }

        // keeps track of books borrowed and notes if there are outstanding fines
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

                // Clear prompting for member name input
                printf("Member name      : %s\n", members[i].name);
                print_loan_status(members[i]);

                if (members[i].outstanding_fine > 0)
                {
                    // sets fine switch value to 1 in case an outstanding fine is found
                    fines = 1;
                }

                break;
            }
        }

        // runs checks and does the correct action promptly
        if (match == 0)
        {   
            // No matching member ID found error displayed to update user
            printf("No member found with the member ID. Please try again.\n");
            continue;
        }

        if (fines == 1)
        {
            // Outstanding fee validated to prevent borrowing against policy

            // Outstanding fee error displayed to update user
            printf("Please pay the outstanding fine before borrowing.\n");
            continue;
        }

        if (books_borrowed == MAX_BORROW)
        {
            // Borrow limit validated to prevent overborrowing

            // Borrow limit reached error displayed to update user
            printf("Borrow limit reached.\n");
            continue;
        }
        break;
    }

    // validates books and checks for available copies or if the book was borrowed
    while (1)
    {
        int match = 0, valid = 1, number = -1;

        // Clear prompting for Book ID input
        int status = read_id("Book ID          : ", temp_books);
        

        if (status == 0)
        {
            // return 0 in case of spaces or input too long to prevent spaces or overflow
            return 0;
        }

        if (strcmp(temp_books, "1") == 0)
        {
            // return 0 in case user chooses to exit to prevent endless loop
            return 0;
        }

        for (int i = 0; i < book_count; i++)
        {
            if (strcmp(temp_books, books[i].id) == 0)
            {
                match = 1;
                number = i;

                // Checks if there are any avauilable copies of requested book
                if (books[i].available_copies <= 0)
                {
                    // No available book copies error displayed to update user
                    printf("No available copies of \"%s\".\n", books[i].title);
                    valid = 0;
                    break;
                }
                break;
            }
        }

        // runs checks and does the correct action promptly

        // skips iteration if valid equals to zero
        if (valid == 0)
            continue;

        for (int i = 0; i < MAX_BORROW; i++)
        {
            // Book already borrowed validated to prevent dublicate borrowing
            if (strcmp(temp_books, members[index].borrowed_book_ids[i]) == 0)
            {
                // Book already borrowed error displayed to update user
                printf("You already borrowed this book.\n");
                valid = 0;
                break;
            }
        }

        // Existing book validated to prevent borrowing non existant book
        if (match == 0)
        {
            // No book found with the book ID error displayed to update user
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
                    // Operation of increasing borrowed count calculated to prevent mismatching borrow count
                    members[index].borrowed_count++;
                    // Operation of reducing available copies calculated to prevent false stock
                    books[number].available_copies--;
                    printf("------------------------------------------------------\n");
                    // Book borrowed success message displayed to update user
                    printf("Book borrowed successfully.\nTitle            : %s\n",
                           books[number].title);
                    // Only displaying loan period of book for privacy, other used variables are kept private.
                    printf("Loan period      : %d days\n", LOAN_DAYS);
                    return 1;
                }
            }
        }
        // return 0 in case borrowing conditions are not met to prevent false book borrowing.
        return 0;
    }
}

// Tao Zirui - ACC2509038
void print_borrowed_books(const struct Member member,
                          const struct Book books[], int book_count)
{
    // lists all books borrowed by the member 
    // Only displaying borrowed book IDs and titles; other member details are not shown here
    printf("------------------------------------------------------\n");
    printf("Borrowed Books:\n");
    if (member.borrowed_count == 0)
        printf("  None\n");
    for (int i = 0; i < member.borrowed_count; i++)
    {
        const char *id = member.borrowed_book_ids[i];
        int index = find_book_by_id(books, book_count, id);
        const char *title;
        // Book index validated to prevent accessing a missing book record
        if (index == -1)
            title = "(title unavailable)";
        else
            title = books[index].title;
        printf(" %d. %-15s  %s\n", i + 1, id, title);
    }
}

// Tao Zirui - ACC2509038
void remove_borrowed_book(struct Member members[], int member_index,
                                 int position)
{
    // deletes one borrowed id then shifts the other entries left so there is no gaps in array
    // Last borrowed book position calculated to prevent shifting past the loan list
    int last = members[member_index].borrowed_count - 1;
    for (int i = position; i < last; i++)
    {
        strcpy(members[member_index].borrowed_book_ids[i],
               members[member_index].borrowed_book_ids[i + 1]);
    }
    // Last slot cleared and borrowed count reduced to prevent an incorrect loan count
    members[member_index].borrowed_book_ids[last][0] = '\0';
    members[member_index].borrowed_count--;
}

// Li Junyang - CST2609028

int return_book(struct Book books[], int book_count, struct Member members[],
                 int member_count)
{
    // processes all calculations and processes for returning a book, then prints receipt to user
    printf("\n");
    printf("======================================================\n");
    printf("                     RETURN BOOK\n");
    printf("======================================================\n");
    int selection;
    int days;
    char member_id[MEMBER_ID_SIZE];
    if (read_id("Member ID        : ", member_id) == 0)
        return 0;

   // Member existence validated to prevent processing an unknown member
    int member_index = find_member_by_id(members, member_count, member_id);
    if (member_index == -1)
    {
        // Member not found error displayed to update user
        printf("Member not found.\n");
        return 0;
    }

    printf("Member name      : %s\n", members[member_index].name);
    print_borrowed_books(members[member_index], books, book_count);
    if (members[member_index].borrowed_count == 0)
        return 0;
    while (1)
    {
        printf("\nBook number      : ");
        int result = scanf("%d", &selection);
        if (result == EOF)
            return 0;
        int extra = check_extra_input();
        if (result == 1 && extra == 0 &&
            selection >= 1 && selection <= members[member_index].borrowed_count)
            break;
        printf("Enter a whole number from %d to %d.\n", 1, members[member_index].borrowed_count);
    }

    while (1)
    {
        printf("Days kept (1-365): ");
        int result = scanf("%d", &days);
        if (result == EOF)
            return 0;
        int extra = check_extra_input();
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

    int late_days;
    if (days > LOAN_DAYS)
        late_days = days - LOAN_DAYS;
    else
        late_days = 0;
    // Fine (RM) charged for overdue days and accumulated into the outstanding balance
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
    printf("Title            : %s\n", books[book_index].title);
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

// Chen Zhigu - CST2609006

void view_member_details(const struct Book books[], int book_count,
                         const struct Member members[], int member_count)
{
    // shows the user their unpaid fines, status and borrowed books
    printf("\n");
    printf("======================================================\n");
    printf("                    MEMBER DETAILS\n");
    printf("======================================================\n");
    // MEMBER DETAILS banner displayed before prompting
    char member_id[MEMBER_ID_SIZE];
    // Member ID read for record lookup; returns in case of invalid input
    if (read_id("Member ID        : ", member_id) == 0)
        return;

    // records index of matched members, then display user information
    // Member record index recorded after matching member ID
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

// Chen Zhigu - CST2609006

long pay_fine(struct Member members[], int member_count)
{
    // accepts a valid fine payment and returns the amount paid in sen
    printf("\n");
    printf("======================================================\n");
    printf("                       PAY FINE\n");
    printf("======================================================\n");
    char member_id[MEMBER_ID_SIZE];
    if (read_id("Member ID        : ", member_id) == 0)
        return 0;
    // Member record index recorded after matching member ID
    int index = find_member_by_id(members, member_count, member_id);
    if (index == -1)
    {
        printf("Member not found.\n");    // Error displayed to update user
        return 0;
    }
    // Outstanding fine converted to sen to prevent floating point rounding error
    long balance = (long)(members[index].outstanding_fine * 100 + 0.5);
    printf("Outstanding fine : RM %.2f\n", members[index].outstanding_fine);
    if (balance == 0)
        return 0;

    // asks user for input, check if input is valid then display a message accordingly
    // Loop repeated until a valid payment amount is entered
    while (1)
    {
        double amount;
        // Clear prompting for payment amount input
        printf("Payment amount   : RM ");
        int result = scanf("%lf", &amount);
        // Returns 0 in case of end of input to prevent further processing
        if (result == EOF)
            return 0;
        // Extra characters validated to prevent invalid input
        int extra = check_extra_input();

        if (result != 1 || extra == 1 || !(amount > 0))
        {
            printf("Enter a positive amount with at most two decimal places.\n");
            continue;
            // Payment amount compared with balance to prevent overpayment
        }
        if (amount > balance / 100.0)
        {
            printf("Invalid amount. Payment cannot exceed RM %.2f.\n",
                   members[index].outstanding_fine);
            continue;
        }

        // Tao Zirui - ACC2509038
        // checks if the amount is compliant with critieria
        // RM payment converted to sen to prevent rounding errors when updating the balance
        long payment = (long)(amount * 100 + 0.5);
        // Payment amount validated to prevent accepting more than two decimal places
        if (amount != payment / 100.0)
        {
            // Invalid payment error displayed to update user
            printf("Enter a positive amount with at most two decimal places.\n");
            continue;
        }

        // Remaining fine calculated in sen to prevent an incorrect balance
        members[index].outstanding_fine = (balance - payment) / 100.0;
        printf("------------------------------------------------------\n");
        // Payment success message displayed to update user
        printf("Payment received.\nOutstanding fine : RM %.2f\n",
               members[index].outstanding_fine);
        return payment;
    }
}



// **** RM charged for ******
// Clear prompting for ****** input
// **** validated to prevent *****
// Operation **** calculated to prevent *****
// Only displaying ***** for privacy, other used variables are kept private.
// **** error displayed to update user
// **** success message displayed to update user
