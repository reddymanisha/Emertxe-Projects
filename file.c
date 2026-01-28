#include <stdio.h>
/* Contains AddressBook structure and function declarations */
#include "file.h"
#include "contact.h"


// -------------------------------------------------------------
// saveContactsToFile()
// Saves all contacts from AddressBook to a CSV file
// -------------------------------------------------------------

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen("contacts.csv","w");
    if(fp == NULL)
    {
        printf("%sError: Unable to open file for writing.%s\n", RED, RESET);
        return;
    }

    fprintf(fp,"%d\n",addressBook->contactCount);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp,"%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("%sContacts saved successfully to contacts.csv!%s\n", GREEN, RESET);
}


// -------------------------------------------------------------
// loadContactsFromFile()
// Loads contacts from CSV file into AddressBook
// -------------------------------------------------------------

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fp = fopen("contacts.csv","r");
    if(fp == NULL)
    {
        printf("%sFile not found. Starting with an empty address book.%s\n", YELLOW, RESET);
        addressBook->contactCount = 0;
        return;
    }

    fscanf(fp,"%d\n",&(addressBook->contactCount));

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("%sContacts loaded successfully from contacts.csv!%s\n", GREEN, RESET);
}
