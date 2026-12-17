#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf(CYAN "\n====================================\n" RESET);
        printf(BOLD GREEN "     ADDRESS BOOK MANAGEMENT\n" RESET);
        printf(CYAN "====================================\n" RESET);

        printf(YELLOW "1. Create Contact\n" RESET);
        printf(YELLOW "2. Search Contact\n" RESET);
        printf(YELLOW "3. Edit Contact\n" RESET);
        printf(YELLOW "4. Delete Contact\n" RESET);
        printf(YELLOW "5. List Contacts\n" RESET);
        printf(RED    "6. Save and Exit\n" RESET);

       printf(CYAN "====================================\n" RESET);
       printf("Enter your choice: ");
        scanf("%d", &choice);
        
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
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf(RED"Saving and Exiting...\n"RESET);
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}
