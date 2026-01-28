//For character handling functions like isalpha() and isdigit().
#include <ctype.h>
//For string operations such as strcmp() and strstr().
#include <string.h>
//For AddressBook structure and contact details.
#include "contact.h"

/* Function to validate name */
int validateName(char str[])
{
    int i = 0;
    // Check that the name contains only alphabets and spaces
    while (str[i])
    {
        if(!(isalpha(str[i]) || str[i] == ' ') )
            return 0;   // Invalid character found
        i++;    
    }
    // All checks passed, valid name
    return 1;
}

/* Function to validate phone number */
int validatePhone(AddressBook * addressBook,char str[])
{
    int len = strlen(str);
    // Check if phone number length is exactly 10 digits
    if(len != 10)
        return 0;

    // Ensure all characters are digits
    int i = 0;    
    while(str[i]) 
    {
        if(!(isdigit(str[i])))
            return 0;
        i++;    
    }

    // check if the entered number is already exists in the address book
    for(int i = 0; i < addressBook -> contactCount; i++)
    {
        if(strcmp(addressBook -> contacts[i].phone,str) == 0)
            return 0;   // Duplicate phone number found
    }

    // All checks passed, valid phone number
    return 1;
}

/* Function to validate email */
int validateEmail(AddressBook * addressBook,char str[])
{
    // check if the entered email is already exists in the address book
    for(int i = 0; i < addressBook -> contactCount; i++)
    {
        if(!strcmp(addressBook -> contacts[i].email,str))
            return 0; // Duplicate found
    }
    
    // check if "@" is present
    char *ptr = strstr(str,"@");
    if(ptr == NULL)
        return 0; // Missing

    //check "." exists after "@"
    char *dptr = strstr(ptr + 1,".");
    if(dptr == NULL)
        return 0; // Missing
        
    int j = 0;
    // Validate characters before '@' (only lowercase letters or digits)
    while(str[j] != *ptr)
    {
        if(!islower(str[j]) && !isdigit(str[j]))
            return 0;
        j++;    
    }

   // Move pointer to character after '@'
    ptr = ptr + 1;
    
    // Check if '.' comes immediately after '@' (invalid)
    if(*ptr == *dptr)
        return 0;

    // Validate characters between '@' and '.'
    while(*ptr != *dptr)
    {
        if(!islower(*ptr) && !isdigit(*ptr))
            return 0;
        ptr++;
    }

    // Move to character after '.'
    dptr = dptr + 1;
    
     // Validate remaining characters after '.'
    while(*dptr)
    {
        if(!islower(*dptr))
            return 0;
        dptr++;
    }

    // All checks passed, valid email
    return 1;
}
