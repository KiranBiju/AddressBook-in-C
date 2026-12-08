#include "addressbook.h"

int validate_email(char email[])
{
    int i;
    int position = -1;
    int count = 0;
    char *ptr = email;
    int com = 0;
    int len = strlen(email);

    //Email cannot be empty
    if (len == 0)
    {
        return 0;
    }

    //Find @ and check allowed characters
    for (i = 0; i < len; i++)
    {
        if (email[i] == '@')
        {
            count++;
            position = i;
        }
        else if (email[i] == '.')
        {
            // '.' is allowed
        }
        else if (!isalnum(email[i]))
        {
            //Any other special character is invalid
            return 0;
        }
    }

    //There must be exactly one '@'
    if (count != 1)
    {
        return 0;
    }

    //At least one character before '@'
    if (position == 0)
    {
        return 0;
    }

    //At least one character after '@'
    if (position == len - 1)
    {
        return 0;
    }

    //Convert uppercase characters to lowercase
    for (i = 0; i < len; i++)
    {
        email[i] = tolower(email[i]);
    }

    //Must end with ".com"
    if (len < 4)
    {
        return 0;
    }

    if (strcmp(&email[len - 4], ".com") != 0)
    {
        return 0;
    }

    //There must be something between '@' and ".com"
    if (position >= len - 5)
    {
        return 0;
    }

    //Check is there more than one ..com
    while ((ptr = strstr(ptr, ".com")) != NULL)
    {
        com++;
        ptr += 4;  
    }

    if (com > 1)
    {
       return 0;
    }

    return 1;
}