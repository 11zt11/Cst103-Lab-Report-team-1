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
    while (1)
    {
        if (members[MAX_MEMBERS - 1].member_ID[0] == 0)
        {
            // initialising variables
            char temp[NAME_LENGTH];
            int index = -1, valid = 1;

            // Printing to user the prompt to enter ID, then storing it
            printf("Enter member ID (enter 1 to go back to home screen): ");
            scanf("%s", temp);

            if (strcmp(temp, "1") == 0)
            {
                return;
            }

            // checking if ID already exists, then checking a free slot to store member ID in struct
            for (int i = 0; i < MAX_MEMBERS; i++)
            {
                if (strcmp(temp, members[i].member_ID) == 0)
                {
                    printf("ID already exists. \n");
                    valid = 0;
                    break;
                }    
                if (members[i].member_ID[0] == 0)
                {
                    index = i;
                    break;
                }
            }

            if (valid == 0)
            {
                continue;
            }

            // copying the member ID from the temp variable to the struct
            strcpy(members[index].member_ID, temp);

            // prompting the user to input member name then storing it to struct
            printf("Please enter member name: ");
            scanf("%s", members[index].name);
        
            // providing update message to user informing them that the member is registered successfully
            printf("\nMember registered successfully! \n");
            break;
        }
        else
        {
            // providing update message to user telling the user that the member storage is full
            printf("Member storage is full. \n");
            return;
        }   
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
        // initialising variables
        int match = 0, fines = 0;

        // Prompting the user for Member ID, then storing it in temporary variable
        printf("Enter Member ID (enter 1 to go back to main menu): ");
        scanf("%s", member_check);

        // checking if user inputed 1, and exiting the function if that is the case.
        if (strcmp(member_check, "1") == 0)
        {
            return;
        }
        
        // checking if the member_ID provided exists in struct
        for (int i = 0; i < MAX_MEMBERS; i++)
        {
            if (strcmp(member_check, members[i].member_ID) == 0)
            {
                match = 1;
                books_borrowed = 0;
                index = i;

                // counts the number of borrowed books that the user have by counting every non-empty array slot in struct
                int j = 0;
                while (j < MAX_BORROW && members[i].borrowed_IDs[j][0] != 0)
                {
                    books_borrowed++;
                    j++;
                }

                // printing the member name and number of books borrowed to user
                printf("Member Name: %s \n", members[i].name);
                printf("Books borrowed: %d of %d \n", books_borrowed, MAX_BORROW);

                // checking if fines exist
                if (members[i].fines > 0)
                {
                    fines = 1;
                }

                break;
            }
        }

        // print update message in case there is no matches, then restart while loop
        if (match == 0)
        {
            printf("No member found with the member ID. Please try again. \n");
            continue;
        }

        // print update message in case the user does have a fine, then restart while loop
        if (fines == 1)
        {
            printf("Can not borrow books while having an outstanding fee. Settle fee first then try again. \n");
            continue;
        }

        // print update message if maximum borrow capacity is reached then restart the loop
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
        // initialising variables
        int match = 0, valid = 1, number = -1;

        // print prompt to user to input book ID then store in temporary variable
        printf("Please enter Book ID (Enter 1 to go back to main menu): ");
        scanf("%s", temp_books);

        // checking if user inputed 1, and exiting the function if that is the case.
        if (strcmp(temp_books, "1") == 0)
        {
            return;
        }

        // checking if provided book ID matches in teh struct
        for (int i = 0; i < MAX_BOOKS; i++)
        {
            if (strcmp(temp_books, books[i].book_ID) == 0)
            {
                match = 1;
                number = i;

                // checking if there are available copies, if there are not, update user and set valid variable to zero 
                if (books[i].available_copies <= 0)
                {
                    printf("No available copies of \"%s\"", books[i].title);
                    valid = 0;
                    break;
                }
                break;
            }
        }

        // checks in the member struct if the book is already borrowed by the user
        for (int i = 0; i < MAX_BORROW; i++)
        {
            if (strcmp(temp_books, members[index].borrowed_IDs[i]) == 0)
            {
                printf("Book is already borrowed, can't borrow the same book again. \n");
                valid = 0;
            }
        }

        // printing update message if the book was not found in struct, then restart the while loop
        if (match == 0)
        {
            printf("No book found with the book ID. Please try again. \n");
            continue;
        }

        // in case all conditions are met to borrow a book:
        if (valid == 1)
        {
            // update the user that book is borrowed succesfully
            printf("The book \"%s\" is borrowed successfully. \n", books[number].title);

            // reduce the number of available books for that book in struct
            books[number].available_copies--;
            
            // store the book ID in the member struct at the first free slot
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
