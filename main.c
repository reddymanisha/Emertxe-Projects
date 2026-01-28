/*
 * Address Book Application
            A simple console-based contact management system that allows users to create, search, edit, delete, list, and save contacts.
 * File       : main.c
 * Description: Entry point for the Address Book program.
                Provides menu to create, search, edit, delete, list, and save contacts.
 * Author: GADDAM MANISHA
 */

#include <stdio.h>
#include "contact.h"
#include <ctype.h>

// Main function - Entry point of Address Book
int main() {
    int choice;     // stores the user's menu choice
    int sortChoice;     // stores the user's sorting choice
    AddressBook addressBook;    // Structure of Address Book
    initialize(&addressBook); // Initialize the address book

    do {
        printf(CYAN "\n==============================\n" RESET);
        printf(BOLD YELLOW "       ADDRESS BOOK MENU      \n" RESET);
        printf(CYAN "==============================\n" RESET);

        printf(GREEN "1. Create contact\n" RESET);
        printf(GREEN "2. Search contact\n" RESET);
        printf(GREEN "3. Edit contact\n" RESET);
        printf(GREEN "4. Delete contact\n" RESET);
        printf(GREEN "5. List all contacts\n" RESET);
        printf(GREEN "6. Save contacts\n" RESET);
        printf(GREEN "7. Exit\n" RESET);

        printf(CYAN "==============================\n" RESET);

        // Read the user's choice
        printf(BOLD BLUE "\nEnter your choice: " RESET);
        scanf("%d", &choice);

        printf("\n");

        // Perform operation based on the user's choice
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                printf(BOLD CYAN "Sort the contacts through\n" RESET);
                printf(BOLD GREEN " 1. Name\n" RESET);
                printf(BOLD GREEN " 2. Number\n" RESET);
                printf(BOLD GREEN " 3. Email\n" RESET);

                printf(BOLD BLUE "Enter the sort choice: " RESET);
                scanf("%d",&sortChoice);          
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf(BOLD YELLOW "Saving...\n" RESET);
                saveContactsToFile(&addressBook);
                break;
            case 7:
                printf(BOLD RED "Exiting...\n" RESET);
                Exit(&addressBook);
                break;
            default:
                printf(BOLD RED "Invalid choice. Please try again.\n" RESET);

        }
    } while (choice != 7);  //Repeat until user selects "exit".
    
       return 0;
}
