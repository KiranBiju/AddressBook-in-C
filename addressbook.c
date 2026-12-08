#include "addressbook.h"

void add_contact(struct AddressBook *addressBook)
{
    struct Contact newContact;
    int i;

    printf("Enter name: ");

    scanf(" %[^\n]", newContact.name);

    while(1)
    {
        printf("Enter phone number: ");

        scanf("%s", newContact.phone);

        if (validate_phone(newContact.phone))
        {
            break;
        }

        printf("Invalid phone number!\n");
        printf("Phone number must contain exactly 10 digits\n");
        printf("Or must start with a digit between 6 and 9.\n");
        printf("----------------------------------------------------------\n");
    }


    //Check Duplicate Phone Number
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, newContact.phone) == 0)
        {
            printf("Phone number already exists!\n");
            printf("----------------------------------------------------------\n");
            return;
        }
    }

    //Enter and Validate Email
    while(1)
    {
        printf("Enter email: ");

        scanf("%s", newContact.email);

        if (validate_email(newContact.email))
        {
            break;
        }

        printf("Invalid email!\n");
        printf("----------------------------------------------------------\n");
        /*
        printf("Email must contain '@', have characters before\n");
        printf("and after '@', Or must end with '.com'.\n");
        printf("Only letters and digits are allowed apart from '@' and '.'.\n");
        */
    }


    //Check Duplicate Email
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email,
                   newContact.email) == 0)
        {
            printf("Email already exists!\n");
            printf("----------------------------------------------------------\n");
            return;
        }
    }


    //Store the new contact
    addressBook->contacts[addressBook->contactCount] = newContact;

    addressBook->contactCount++;

    save_contacts(addressBook);

    printf("\nContact added successfully!\n");
    printf("----------------------------------------------------------\n");
}

void search_contact(struct AddressBook *addressBook)
{
    int choice;
    int i;
    int found = 0;

    char search_name[50];
    char search_phone[15];
    char search_email[50];

    //Reset index record size
    addressBook->ir_size = 0;

    printf("\nSearch Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        //Search by Name
        case 1:

            printf("Enter name: ");
            scanf(" %49s", search_name);

            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].name, search_name) == 0)
                {
                    //Store matching contact index
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;

                    if (found == 0)
                    {
                        printf("\nS.No\tName\t\tPhone\t\tEmail\n");
                        printf("----------------------------------------------------------\n");
                    }

                    printf("%d\t%-15s %-15s %s\n",
                           addressBook->ir_size,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    found = 1;
                }
            }

            printf("----------------------------------------------------------\n");

            break;


        //Search by Phone Number
        case 2:

            printf("Enter phone number: ");
            scanf("%14s", search_phone);

            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].phone,
                           search_phone) == 0)
                {
                    //Store matching contact index
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;

                    if (found == 0)
                    {
                        printf("\nS.No\tName\t\tPhone\t\tEmail\n");
                        printf("----------------------------------------------------------\n");
                    }

                    printf("%d\t%-15s %-15s %s\n",
                           addressBook->ir_size,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    found = 1;
                }
            }

            printf("----------------------------------------------------------\n");

            break;


        //Search by Email
        case 3:

            printf("Enter email: ");
            scanf("%49s", search_email);

            //Convert search email to lowercase
            for(i = 0; search_email[i] != '\0'; i++)
            {
                search_email[i] = tolower(search_email[i]);
            }

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].email,
                           search_email) == 0)
                {
                    //Store matching contact index
                    addressBook->index_record[addressBook->ir_size] = i;
                    addressBook->ir_size++;

                    if (found == 0)
                    {
                        printf("\nS.No\tName\t\tPhone\t\tEmail\n");
                        printf("----------------------------------------------------------\n");
                    }

                    printf("%d\t%-15s %-15s %s\n",
                           addressBook->ir_size,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);

                    found = 1;
                }
            }

            printf("----------------------------------------------------------\n");

            break;


        default:

            printf("Invalid search choice!\n");
            return;
    }


    if (found == 0)
    {
        printf("\nContact not found!\n");
        printf("----------------------------------------------------------\n");
    }
}

void edit_contact(struct AddressBook *addressBook)
{
    int i;
    int choice, choice1;
    int index;

    //Search for the contact
    search_contact(addressBook);

    //No contact found
    if(addressBook->ir_size == 0)
    {
        return;
    }

    //If multiple contacts are found
    if (addressBook->ir_size > 1)
    {
        printf("\nMultiple contacts found.\n");
        printf("Enter the S.No of the contact you want to edit: ");
        scanf("%d", &choice);

        if (choice < 1 || choice > addressBook->ir_size)
        {
            printf("Invalid choice!\n");
            printf("----------------------------------------------------------\n");
            return;
        }

        //Get actual contact index from index_record
        index = addressBook->index_record[choice - 1];
    }
    else
    {
        //Only one contact found
        index = addressBook->index_record[0];
    }

    //Display selected contact
    printf("\nContact selected for editing:\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    printf("\nWhich Option you want to edit:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice1);

    switch(choice1)
    {
        case 1: //Edit Name
            printf("\nEnter new Name: ");
            scanf(" %49s", addressBook->contacts[index].name);
            break;

    
        case 2: //Edit Phone
            printf("Enter new Phone Number: ");
            scanf("%14s", addressBook->contacts[index].phone);
            break;

        case 3: //Edit Email
            printf("Enter new Email: ");
            scanf("%49s", addressBook->contacts[index].email);
            break;

        default:
            printf("Invalid search choice!\n");
            return;

    }

    save_contacts(addressBook);
    
    printf("\nContact edited successfully!\n");
    printf("----------------------------------------------------------\n");
}

void delete_contact(struct AddressBook *addressBook)
{
    int i;
    int choice;
    int index;
    char confirm;

    // Search for the contact
    search_contact(addressBook);

    // No contact found
    if (addressBook->ir_size == 0)
    {
        return;
    }

    // If multiple contacts are found
    if (addressBook->ir_size > 1)
    {
        printf("\nMultiple contacts found.\n");
        printf("Enter the S.No of the contact you want to delete: ");
        scanf("%d", &choice);

        if (choice < 1 || choice > addressBook->ir_size)
        {
            printf("Invalid choice!\n");
            printf("----------------------------------------------------------\n");
            return;
        }

        // Get actual contact index from index_record
        index = addressBook->index_record[choice - 1];
    }
    else
    {
        // Only one contact found
        index = addressBook->index_record[0];
    }

    // Display selected contact
    printf("\nContact selected for deletion:\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    // Confirmation
    printf("\nDo you want to delete this contact (y/n): ");
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y')
    {
        // Shift contacts one position to the left
        for (i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        // Decrease contact count
        addressBook->contactCount--;

        // Reset search result size
        addressBook->ir_size = 0;

        save_contacts(addressBook);

        printf("\nContact deleted successfully!\n");
    }
    else if (confirm == 'n' || confirm == 'N')
    {
        printf("\nDelete operation cancelled.\n");
    }
    else
    {
        printf("\nInvalid choice. Delete operation cancelled.\n");
    }

    printf("----------------------------------------------------------\n");
}

void list_contacts(struct AddressBook *addressBook)
{
    int i;

    //Check whether Address Book is empty
    if (addressBook->contactCount == 0)
    {
        printf("\nAddress Book is empty!\n");
        return;
    }


    //Display heading
    printf("\n");
    printf("S.No\tName\t\tPhone\t\tEmail\n");
    printf("----------------------------------------------------------\n");


    //Display all contacts
    for (i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d\t%-15s %-15s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    printf("----------------------------------------------------------\n");
}