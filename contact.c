#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"


void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

//list contacts

void listContacts(AddressBook *addressBook) 
{
    int i,j;
    Contact temp;

    if (addressBook->contactCount == 0)
    {
        printf("No contacts found.\n");
        return;
    }

    // sorting in alphabetical order 

    for(i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(j = i + 1; j < addressBook->contactCount; j++)
        {
            if(strcmp(addressBook->contacts[i].name,
                      addressBook->contacts[j].name) > 0)
            {
                temp = addressBook->contacts[i];
                addressBook->contacts[i] = addressBook->contacts[j];
                addressBook->contacts[j] = temp;
            }
        }
    }

    //display the list of contacts

    for (i = 0; i < addressBook->contactCount; i++)
    {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[i].name);
        printf("Phone : %s\n", addressBook->contacts[i].phone);
        printf("Email : %s\n", addressBook->contacts[i].email);
    }
}



void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

//create contact

int valid_name(char s[])
{
    int i;
    if(s[0] == '\0')
        return 0;

    for(i = 0;s[i] != '\0';i++)
    {
        if(!isalpha(s[i]) && s[i] != '.' && s[i] != ' ')
        {
            return 0;
        }
    }
    return 1;
}


int valid_number(AddressBook *addressBook, char s[], int current)
{
    int i , j;
    if(strlen(s) != 10)
        return 0;
    for(i = 0;s[i] != '\0';i++)
    {
        if(!isdigit((unsigned char)s[i]))
        {
            return 0;
        }
    }

    for(j = 0;j < addressBook -> contactCount;j++)
    {
        if(j != current && strcmp(addressBook ->contacts[j].phone, s) == 0)
        {
            printf("Number already exists , recheck the number\n");
            return 0;
        }
    }
    
    return 1;
}

int valid_mail(AddressBook *addressBook,char s[],int current)
{
    int i ,j;

    for(i = 0;i < strlen(s);i++)
    if(!islower(s[i]) && !isdigit((unsigned char)s[i]) && s[i] != '@' && s[i] != '.')
    {
        return 0;
    }

    for(j = 0;j < addressBook -> contactCount;j++)
    
    {
        if(j != current && strcmp(addressBook -> contacts[j] . email ,s) == 0)
        {
            printf("Email already exists , recheck the entered email\n");
            return 0;
        }
    }
    return 1;
} 

void createContact(AddressBook *addressBook)
{
    Contact *c;

    c = &addressBook->contacts[addressBook->contactCount];
    
    do
    {
        printf("Enter name: ");
        scanf(" %49[^\n]", c->name);
        
        if(!valid_name(c->name))
        {
            printf("Invalid name , please enter a valid name again\n");
        }
    }while(!valid_name(c-> name));

    do
    {
        printf("Enter phone number: ");
        scanf("%14s", c->phone);
        
        if(!valid_number(addressBook,c->phone, -1))
        {
            printf("Invalid number , please enter a valid number again\n");
        }
    }while(!valid_number(addressBook,c-> phone, -1));

    do
    {
        printf("Enter email: ");
        scanf("%49s", c->email);
        
        if(!valid_mail(addressBook,c ->email, -1))
        {
            printf("Invalid email , please eneter valid email\n");
        }
    }while(!valid_mail(addressBook,c -> email, -1));  
    
    addressBook -> contactCount++;

    printf("\nContact created successfully!\n");
} 

void searchContact(AddressBook *addressBook) 
{
    int choice, i, found = 0;
    char search[50];

    printf("\nSearch Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter search value: ");
    scanf(" %49[^\n]", search);

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (choice == 1 && strcmp(addressBook->contacts[i].name, search) == 0)
        {
            found = 1;
        }
        else if (choice == 2 && strcmp(addressBook->contacts[i].phone, search) == 0)
        {
            found = 1;
        }
        else if (choice == 3 && strcmp(addressBook->contacts[i].email, search) == 0)
        {
            found = 1;
        }
        else
        {
            continue;
        }

        printf("\nContact found!\n");
        printf("Name : %s\n", addressBook->contacts[i].name);
        printf("Phone : %s\n", addressBook->contacts[i].phone);
        printf("Email : %s\n", addressBook->contacts[i].email);
    }

    if (!found)
    {
        printf("\nContact not found.\n");
    }
}

void editContact(AddressBook *addressBook)
{
    int choice, edit, i, found = 0;
    char search[50];

    printf("\nSearch contact by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter search value: ");
    scanf(" %49[^\n]", search);

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 && strcmp(addressBook->contacts[i].name, search) == 0) ||
            (choice == 2 && strcmp(addressBook->contacts[i].phone, search) == 0) ||
            (choice == 3 && strcmp(addressBook->contacts[i].email, search) == 0))
        {
            found = 1;

            printf("\nContact found!\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);

            printf("\nWhat do you want to edit?\n");
            printf("1. Name\n");
            printf("2. Phone\n");
            printf("3. Email\n");
            printf("Enter choice: ");
            scanf("%d", &edit);

            if (edit == 1)
            {
                do
                {
                    printf("Enter new name: ");
                    scanf(" %49[^\n]", addressBook->contacts[i].name);

                    if (!valid_name(addressBook->contacts[i].name))
                    {
                        printf("Invalid name. Try again.\n");
                    }
                } while (!valid_name(addressBook->contacts[i].name));
            }
            else if (edit == 2)
            {
                char new_phone[20];
                int valid;
                do
                {
                    printf("Enter new phone: ");
                    scanf("%19s", new_phone);

                    valid = valid_number(addressBook, new_phone, i);

                    if (!valid)
                    {
                        printf("Invalid number. Try again.\n");
                    }
                } while(!valid);
                strcpy(addressBook->contacts[i].phone, new_phone);
            }
            else if (edit == 3)
            {
                int valid;
                do
                {
                    printf("Enter new email: ");
                    scanf("%49s", addressBook->contacts[i].email);

                    valid = valid_mail(addressBook, addressBook->contacts[i].email, i);

                    if (!valid)
                    {
                        printf("Invalid email. Try again.\n");
                    }
                } while (!valid);
            }
            else
            {
                printf("Invalid choice.\n");
                return;
            }

            printf("\nContact updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("\nContact not found.\n");
}

void deleteContact(AddressBook *addressBook)
{
    int choice, i, j, found = 0;
    char search[50];

    printf("\nDelete contact by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter search value: ");
    scanf(" %49[^\n]", search);

    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((choice == 1 && strcmp(addressBook->contacts[i].name, search) == 0) ||
            (choice == 2 && strcmp(addressBook->contacts[i].phone, search) == 0) ||
            (choice == 3 && strcmp(addressBook->contacts[i].email, search) == 0))
        {
            found = 1;

            for (j = i; j < addressBook->contactCount - 1; j++)
            {
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }

            addressBook->contactCount--;

            printf("\nContact deleted successfully!\n");
            break;
        }
    }

    if (!found)
    {
        printf("\nContact not found.\n");
    }
}
