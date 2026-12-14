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
    // Implementation for borrowing a book  TODO
    char member_check[NAME_LENGTH];
    char temp_books[MAX_BORROW][TITLE_LENGTH];
    int books_borrowed = 0, index = -1; //to be used later
    while (1)
    {
        int match = 1, fines = 0;
        printf("Enter Member ID: ");
        scanf("%s", member_check);
        
        for (int i = 0; i < MAX_MEMBERS; i++)
        {
            if (strcmp(member_check, members[i].member_ID) == 0)
            {
                match = 1;
                books_borrowed = 0;
                index = i;
                int j = 0;
                while (j < MAX_BORROW && members[i].borrowed_ID[j][0] != 0)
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
            else
            {
                match = 0;
                continue;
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
}
