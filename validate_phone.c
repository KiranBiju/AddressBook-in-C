#include "addressbook.h"

int validate_phone(char phone[])
{
    int i;

    //Check exactly 10 characters
    if (strlen(phone) != 10)
    {
        return 0;
    }

    //Check every character is a digit
    for (i = 0; i < 10; i++)
    {
        if (!isdigit(phone[i]))
        {
            return 0;
        }
    }

    //First digit must be 6, 7, 8 or 9
    if (phone[0] < '6' || phone[0] > '9')
    {
        return 0;
    }

    return 1;
}
