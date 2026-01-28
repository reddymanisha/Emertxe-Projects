#ifndef FILE_H
#define FILE_H

#include "contact.h"

/* File handling functions for the Address Book,Provides functionality to save and load contacts from persistent storage.*/

/* Save all contacts from the address book to a file */
void saveContactsToFile(AddressBook *addressBook);
/* Load contacts from a file into the address book */
void loadContactsFromFile(AddressBook *addressBook);

#endif
