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

void register_new_member(struct Member members[])
{
    // Implementation for registering a new member
    if (members[MAX_MEMBERS - 1].member_ID[0] == 0)
    {
        char temp[NAME_LENGTH];
        int index;
        printf("Enter member ID: ");
        scanf("%s", temp);

        for (int i = 0; i < MAX_MEMBERS; i++)
        {
            if (strcmp(temp, members[i].member_ID) == 0)
            {
                printf("ID already exists. \n");
                return;
            }    
            if (members[i].member_ID[0] == 0)
            {
                index = i;
                break;
            }
        }

        strcpy(members[index].member_ID, temp);

        printf("Please enter member name: ");
        scanf("%s", members[index].name);
    
        printf("\nMember registered successfully! \n");
    }
    else
    {
        printf("Member storage is full. \n");
        return;
    }   
}

void borrow_book(struct Member members[], struct Book books[])
{
    // Implementation for borrowing a book
    char member_check[NAME_LENGTH];
    char temp_books[TITLE_LENGTH];
    int books_borrowed = 0, index = -1; //to be used later

    // getting user info and validating it
    while (1)
    {
        int match = 0, fines = 0;
        printf("Enter Member ID (enter 1 to go back to main menu): ");
        scanf("%s", member_check);

        if (strcmp(member_check, "1") == 0)
        {
            return;
        }
        
        for (int i = 0; i < MAX_MEMBERS; i++)
        {
            if (strcmp(member_check, members[i].member_ID) == 0)
            {
                match = 1;
                books_borrowed = 0;
                index = i;
                int j = 0;
                while (j < MAX_BORROW && members[i].borrowed_IDs[j][0] != 0)
                {
                    books_borrowed++;
                    j++;
                }
                printf("Member Name: %s \n", members[i].name);
                printf("Books borrowed: %d of %d \n", books_borrowed, MAX_BORROW);

                if (members[i].fines > 0)
                {
                    fines = 1;
                }

                break;
            }
        }

        if (match == 0)
        {
            printf("No member found with the member ID. Please try again. \n");
            continue;
        }

        if (fines == 1)
        {
            printf("Can not borrow books while having an outstanding fee. Settle fee first then try again. \n");
            continue;
        }

        if (books_borrowed == MAX_BORROW)
            {
                printf("\n Maximum allowed borrowed book capacity exceeded, you can not borrow more books. \n");
                continue;
            }
        break;
    }

    // getting book info and validating it

    while (1)
    {
        int match = 0, valid = 1, number = -1;
        printf("Please enter Book ID (Enter 1 to go back to main menu): ");
        scanf("%s", temp_books);

        if (strcmp(temp_books, "1") == 0)
        {
            return;
        }

        for (int i = 0; i < MAX_BOOKS; i++)
        {
            if (strcmp(temp_books, books[i].book_ID) == 0)
            {
                match = 1;
                number = i;
                if (books[i].available_copies <= 0)
                {
                    printf("No available copies of \"%s\"", books[i].title);
                    valid = 0;
                    break;
                }
                break;
            }
        }

        for (int i = 0; i < MAX_BORROW; i++)
        {
            if (strcmp(temp_books, members[index].borrowed_IDs[i]) == 0)
            {
                printf("Book is already borrowed, can't borrow the same book again. \n");
                valid = 0;
            }
        }

        if (match == 0)
        {
            printf("No book found with the book ID. Please try again. \n");
            continue;
        }

        if (valid == 1)
        {
            printf("The book \"%s\" is borrowed successfully. \n", books[number].title);
            books[number].available_copies--;
            
            for (int i = 0; i < MAX_BORROW; i++)
            {
                if (members[index].borrowed_IDs[i][0] == 0)
                {
                    strcpy(members[index].borrowed_IDs[i], temp_books);
                    break;
                }
            }

        }

        break;
    }
}
