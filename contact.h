#ifndef CONTACT_H
#define CONTACT_H


#define RESET       "\033[0m"   // Reset all attributes
#define BOLD        "\033[1m"   // Bold text
#define UNDERLINE   "\033[4m"   // Underlined text

#define BLACK       "\033[30m"
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"

#define BRIGHT_BLACK   "\033[90m"
#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_BLUE    "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"



// Maximum number of contacts allowed in the address book
#define MAX_CONTACTS 100

/* Structure to store individual contact details */
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

/* Structure to store the address book */
typedef struct {
    Contact contacts[100];  // Array of contacts
    int contactCount;   // Current number of contacts
} AddressBook;

/* Function Prototypes */


/* Create a new contact and add it to the address book */
void createContact(AddressBook *addressBook);

/* Search for a contact by name, phone, or email */
int searchContact(AddressBook *addressBook);

/* Edit details of an existing contact */
void editContact(AddressBook *addressBook);

/* Delete a contact from the address book */
void deleteContact(AddressBook *addressBook);

/* List all contacts, optionally sorted by name, phone, or email */
void listContacts(AddressBook *addressBook, int sortCriteria);

/* Initialize the address book (load from file if available) */
void initialize(AddressBook *addressBook);

/* Save all contacts to a file for persistent storage */
void saveContactsToFile(AddressBook *addressBook);

/* Exit the program safely */
void Exit(AddressBook *addressBook);

/* Validate a contact name (letters and spaces only) */
int validateName(char str[]);

/* Validate a phone number (10 digits, not duplicate) */
int validatePhone(AddressBook *addressBook, char str[]);

/* Validate an email (format check and not duplicate) */
int validateEmail(AddressBook *addressBook, char str[]);



#endif
