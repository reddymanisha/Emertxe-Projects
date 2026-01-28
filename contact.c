//For input/output functions
#include <stdio.h>
//For memory and exit functions
#include <stdlib.h>
//For string handling
#include <string.h>
// Defines the AddressBook structure and contact details
#include "contact.h"
//Provides file handling functions for saving/loading contacts
#include "file.h"
//For character validation
#include <ctype.h>

/* Function to list and sort contacts based on selected criteria */
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    int result = 0;

    // Bubble sort based on chosen field
    for(int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if(sortCriteria == 1)
                result = strcmp(addressBook->contacts[j].name, addressBook->contacts[j+1].name);
            else if(sortCriteria == 2)
                result = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone);
            else if(sortCriteria == 3)
                result = strcmp(addressBook->contacts[j].email, addressBook->contacts[j+1].email);

            if(result > 0)
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j+1];
                addressBook->contacts[j+1] = temp;
            }
        }
    }

    // Table Header with bold and colored text
    printf(CYAN "----------------------------------------------------------------------------\n" RESET);
    printf(BOLD YELLOW "| %-3s | %-20s | %-15s | %-25s |\n" RESET,
           "ID", "NAME", "PHONE", "EMAIL");
    printf(CYAN "----------------------------------------------------------------------------\n" RESET);

    // Print all contacts with column-based colors
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| " RED "%-3d" RESET " | " GREEN "%-20s" RESET " | " BLUE "%-15s" RESET " | " MAGENTA "%-25s" RESET " |\n",
               i,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf(CYAN "----------------------------------------------------------------------------\n" RESET);
}



/* Function to initialize the address book */
void initialize(AddressBook *addressBook) {
    // Load existing contacts from the file into the address book
    loadContactsFromFile(addressBook);
}



/* Function to create a new contact and add it to the address book */
void createContact(AddressBook *addressBook)
{
    char name[50];
    char phone[12];
    char email[30];

    // Get and validate contact name
    printf(BOLD CYAN "Name: " RESET);
    scanf(" %49[^\n]", name);
    if(validateName(name))
        strcpy(addressBook->contacts[addressBook->contactCount].name, name);  
    else  
    {
        printf(RED "Enter valid name!\n" RESET);
        return;
    }    

    // Clear newline from input buffer
    getchar();
        
    // Get and validate contact phone number
    printf(BOLD CYAN "Number: " RESET);
    scanf(" %11s", phone);
    if(validatePhone(addressBook, phone))        
        strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    else
    {
        printf(RED "Enter valid number!\n" RESET);
        return;
    }    

    // Get and validate contact email
    printf(BOLD CYAN "Email: " RESET);
    scanf(" %29s", email);
    if(validateEmail(addressBook, email))        
        strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    else
    {
        printf(RED "Enter valid email!\n" RESET); 
        return;
    }      
    
    // Display success message and increment contact count
    printf(GREEN BOLD "Contact created successfully!\n" RESET);
    ++addressBook->contactCount;
}




/* Function to search for a contact in the address book */
int searchContact(AddressBook *addressBook) 
{   
    int choice;

    // Prompt for search criteria
    printf("\n%sSearch the contacts through:%s\n", BOLD CYAN, RESET);
    printf(" %s1.%s Name\n %s2.%s Number\n %s3.%s Email\n",
        BOLD GREEN, RESET, BOLD GREEN, RESET, BOLD GREEN, RESET);

    printf("\n%sEnter the choice:%s ", BOLD YELLOW, RESET);
    scanf("%d", &choice);

    char str[50];
    printf("%sSearch your contact:%s ", BOLD MAGENTA, RESET);
    getchar(); // Clear input buffer
    scanf("%49[^\n]", str);

    
    int found = 0;
    char *result = NULL;

    // Table header
    printf("\n%s--------------------------------------------------------------------------%s\n", CYAN, RESET);
    printf("%s| %-3s | %-20s | %-15s | %-25s |%s\n",
            BOLD CYAN, "ID", "NAME", "PHONE", "EMAIL", RESET);
    printf("%s--------------------------------------------------------------------------%s\n", CYAN, RESET);

    // Loop through all contacts
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (choice == 1)
            result = strcasestr(addressBook->contacts[i].name, str);
        else if (choice == 2)
            result = strcasestr(addressBook->contacts[i].phone, str);
        else if (choice == 3)
            result = strcasestr(addressBook->contacts[i].email, str);
        else {
            printf("%sInvalid choice!%s\n", RED, RESET);
            return -1;
        }

        if (result != NULL)
        {
            found = 1;

            // Print matching row with column-specific colors
            printf("%s| %s%-3d%s | %s%-20s%s | %s%-15s%s | %s%-25s%s |%s\n",
                CYAN,                          // border
                GREEN, i, RESET,               // ID in green
                YELLOW, addressBook->contacts[i].name, RESET,   // Name in yellow
                BLUE, addressBook->contacts[i].phone, RESET,    // Phone in blue
                MAGENTA, addressBook->contacts[i].email, RESET, // Email in magenta
                CYAN                           // border
            );
        }
    }

    printf("%s--------------------------------------------------------------------------%s\n", CYAN, RESET);

    if (!found) {
        printf("%sNo matching contacts found.%s\n", RED, RESET);
    }

    return found;
}


/* Function to edit an existing contact */
void editContact(AddressBook *addressBook)
{
    int ret = searchContact(addressBook);

    // If no matching data found, exit edit mode
    if(ret == 0)
        printf(RED "Data not found!\n" RESET);
    else
    {
        int index;
        printf(BOLD CYAN "Enter the index which you want to edit: " RESET);
        scanf("%d",&index);

        int choice;
        printf("\nEdit the contact of \n 1.Name\n 2.Number\n 3.Email\n");
        printf(BOLD CYAN "\nEnter the choice: " RESET);
        scanf("%d",&choice);

        char data[50];
        printf(BOLD CYAN "Enter the data of your choice: " RESET);
        scanf(" %[^\n]",data);

        // Validate and update the selected field
        if(choice == 1)
        {
            int ret = validateName(data);
            if(ret == 0)
            {
                printf(RED "Print valid name\n" RESET);
                return;
            }
            else    
                strcpy(addressBook->contacts[index].name, data);
        }
        else if(choice == 2)
        {
            int ret =  validatePhone(addressBook,data);
            if(ret == 0)
            {
                printf(RED "Print valid contact number\n" RESET);
                return;
            }    
            else 
                strcpy(addressBook->contacts[index].phone, data);
        }
        else if(choice == 3)
        {   
            int ret = validateEmail(addressBook,data); 
            if(ret == 0)
            {
                printf(RED "Print valid Email\n" RESET);
                return;
            }    
            else   
                strcpy(addressBook->contacts[index].email, data); 
        }  

        // Display updated contact list in table format with column colors
        printf(CYAN "----------------------------------------------------------------------------\n" RESET);
        printf(YELLOW BOLD "| %-3s | %-20s | %-15s | %-25s |\n" RESET,
               "ID", "NAME", "PHONE", "EMAIL");
        printf(CYAN "----------------------------------------------------------------------------\n" RESET);

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            printf(GREEN "| %-3d | " RESET BOLD BLUE "%-20s" RESET GREEN " | " RESET BOLD MAGENTA "%-15s" RESET GREEN " | " RESET BOLD CYAN "%-25s" RESET GREEN " |\n" RESET,
                   i,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }

        printf(CYAN "----------------------------------------------------------------------------\n" RESET);
        printf(GREEN BOLD "\nEdited successfully!\n" RESET);       
    }    
}



/* Function to delete a contact */
void deleteContact(AddressBook *addressBook)
{
    int ret = searchContact(addressBook);

    // If no matching data found, exit delete mode
    if(ret == 0)
        printf(RED "Data not found!\n" RESET);
    else
    {
        int index;
        printf(BOLD CYAN "Enter the index which you want to delete: " RESET);
        scanf("%d",&index);

        // Shift contacts to remove the selected entry
        for(int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        --addressBook->contactCount;

        printf(GREEN BOLD "\nUpdated contact list after deletion: \n\n" RESET);

        // Display the updated list of contacts in table format
        printf(CYAN "----------------------------------------------------------------------------\n" RESET);
        printf(YELLOW BOLD "| %-3s | %-20s | %-15s | %-25s |\n" RESET,
               "ID", "NAME", "PHONE", "EMAIL");
        printf(CYAN "----------------------------------------------------------------------------\n" RESET);

        for(int i = 0; i < addressBook->contactCount; i++)
        {
            printf(GREEN "| %-3d | " RESET BOLD BLUE "%-20s" RESET GREEN " | " RESET BOLD MAGENTA "%-15s" RESET GREEN " | " RESET BOLD CYAN "%-25s" RESET GREEN " |\n" RESET,
                   i,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }

        printf(CYAN "----------------------------------------------------------------------------\n" RESET);
    }
}


/* Function to exit the program */
void Exit(AddressBook *addressBook)
{
    printf(YELLOW BOLD "Exiting Address Book... Goodbye!\n" RESET);
    exit(0);    // Terminates the program
}
