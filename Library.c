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
        char temp[MAX_MEMBERS];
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

void borrow_book(struct Member member, struct Book book)
{
    // Implementation for borrowing a book  TODO
}
