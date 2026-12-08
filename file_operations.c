#include "addressbook.h"

void save_contacts(struct AddressBook *addressBook)
{
    FILE *fp = fopen("database.csv", "w");
    int i;

    if (fp == NULL)
    {
        return;
    }

    for (i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);
    //printf("Contacts saved successfully.\n");
}

void load_contacts(struct AddressBook *addressBook)
{
    FILE *fp = fopen("database.csv", "r");
    int i = 0;

    if (fp == NULL)
    {
        addressBook->contactCount = 0;
        return;
    }

    addressBook->contactCount = 0;

    while (fscanf(fp, "%[^,],%[^,],%[^\n]\n",
                  addressBook->contacts[i].name,
                  addressBook->contacts[i].phone,
                  addressBook->contacts[i].email) == 3)
    {
        i++;
        addressBook->contactCount++;
    }

    fclose(fp);
    //printf("Contacts loaded successfully.\n");
}