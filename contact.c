#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}
// Validations for Name,Phone and Email
int validatename(char *name)
{
int count=0;
for(int i=0;name[i]!='\0';i++)
{
if((isalpha(name[i]))==0)//isalpha return 1 for alphabet.
 {
    return 1;
 }
 return 0;
}
}

int validatephone(char *phone)
{
int i;
int count=0;
for(i=0;phone[i]!='\0';i++)
{
    if(isdigit(phone[i]))//check it digits or not; if not digit return 0.
    count++;    
}
{
    if(strlen(phone)==10 && count==10)
    {
        return 0;
    }
    return 1;
}
}
int validateemail(char *email)//function for validation email
{
    char *p=strstr(email,"@gmail.com");
    if(p==NULL)
    {
        return 1;
    }
    if(strstr(p+1,"@gmail.com")!=NULL)
    {
        return 1;
    }
    int i=0;
    while(email[i])
    {
        if(isspace(email[i]) || isupper(email[i]))//checking for uppercase and space if present return 0 else return 1.
        {
            return 1;
        }
        return 0;
    }
}
int duplicate(AddressBook *book,char *name,char *phone,char*email)//Function to check already present in list or not.
{
for(int i=0;i<book->contactCount;i++)
{
    if(strlen(name)!=0 && (strcmp(book->contacts[i].name,name))==0)
    {
        return 1;
    }
    else if(strlen(phone)!=0 && (strcmp(book->contacts[i].phone,phone))==0)
    {
        return 2;
    }
    else if(strlen!=0 && (strcmp(book->contacts[i].email,email))==0)
    {
        return 3;
    }
}
return 0;
}
// Logic for Create Contact.
void createContact(AddressBook *addressBook)
{
  char read_name[50];
  char read_phone[20];
  char read_mail[50];
  printf("Enter the Name,Phone,Email\n");
  int i=1;
  while(i)
  {
    printf("Enter the Name:\n");
    scanf(" %[^\n]",read_name);
    printf("Enter the Phone:\n");
    scanf(" %[^\n]",read_phone);
    printf("Enter the Email:\n");
    scanf(" %[^\n]",read_mail);

    if(validatename(read_name))
    {
        printf("\nName is not Valid :\n");
        continue;
    }
    if(validatephone(read_phone))
    {
        printf(RED"\nPhone number is not valid,Please enter 10 digit number\n"RESET);
        continue;
    }
    if(validateemail(read_mail))
    {
        printf(RED"Email is not valid :\n"RESET);
        continue;
    }
    int x=0;
    x=duplicate(addressBook, read_name, read_phone, read_mail);
    if(x)
    {
        switch(x)//if comes here values 1 2 3 it comes inside else it canot inside when having duplicates.
        {
        case 1:
        {
            printf("You are printing same name\n");
        }
        break;
        case 2:
        {
            printf("You are entering same number\n");
        }
        break;
        case 3:
        {
            printf("You are entering same email\n");
            break;
        }
    }
        continue;// its comes indise the loop when its has duplicate for going to again read name here continue for next iteration of while
    }
    
    strcpy(addressBook->contacts[addressBook->contactCount].name,read_name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,read_phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email,read_mail);
    (addressBook->contactCount++);
    printf(MAGENTA"Your contact saved successfully"RESET);
    i=0;
 }
return;
} 
// Logic for Search Contact.   
void searchContact(AddressBook *addressBook) 
{
  int option;
  char search[100];
  int searchflag=0;
  printf("Please select the choise for search contact :\n");
  printf("1-For searching by name\n");
  printf("2-For searching by phone\n");
  printf("3-For seaching by email\n");
  scanf("%d",&option);
  switch(option)
  {
    case 1:
    printf("Enter the name\n");
    scanf(" %[^\n]",search);
    printf("\nName\t\tPhone\t\tEmail\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strstr(addressBook->contacts[i].name,search)!=NULL)
        {
        printf("%s\t%s\t%s\n",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
            searchflag++;
        }
    }
    if(searchflag==0)
    {
        printf("Contact is Not found");
    }
    break;

    case 2:
    printf("Enter the Phone\n");
    scanf(" %[^\n]",search);
    printf("Name\t\tphone\t\tEmail\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strstr(addressBook->contacts[i].phone,search)!=NULL)
        {
            printf("%s\t%s\t%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
                searchflag++;
        }
    }
    if(searchflag==0)
    {
        printf("Contact is Not found");
    }
    break;

    case 3:
    printf("Enter the Email\n");
    scanf(" %[^\n]",search);
    printf("Name\t\tPhone\t\tEmail\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strstr(addressBook->contacts[i].email,search)!=NULL)
        {
            printf("%s\t%s\t%s",
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
            searchflag++;
        }
    }
    if(searchflag==0)
    {
        printf("Contact is not found");
    }
    break;
    default:
    {
        printf("Invalid Choice Please enter the valid choice");
    }
    searchContact(addressBook);
  }
}
// Logic for edit Contact.
void editContact(AddressBook *addressBook)
{
int arrfound[15];
char search[50];
int j=0, k=0;
int falgfound=0;
int editflag=0;
while(k<3)
{
    falgfound=0;
    editflag=0;
    printf("Enter the Contact which you edit:");
    scanf(" %[^\n]",search);
    for(int i=0;i<addressBook->contactCount;i++)
    {
    if(strstr(addressBook->contacts[i].name,search))
    {
        arrfound[falgfound]=i;
        printf("%d",falgfound+1);
        printf("%s\t",addressBook->contacts[i].name);
        printf("%s\t",addressBook->contacts[i].phone);
        printf("%s\n",addressBook->contacts[i].email);
        printf("\n");
        editflag=1;// if name is found editfalg be 1
        falgfound++;// j=Foundflag
    }
    }
    if(!editflag)
    {
        printf("Name is not found\n You lose %d out of 3 chances\n",k+1);
        k++;
    }
    else
    break;
}
    if(k==3)
    return;
int index;
printf("Enter which index you want to edit:");
scanf("%d",&index);
index--;
if(index>=0 && index<falgfound)
{
    j=arrfound[index];
}
else
{
printf("You are entering wrong index\n");
return;
}
printf("Enter the what you want change Name/Phone/Email\n");
printf("1-Name\t2-Phone\t3-Email\n");
int option;
scanf("%d",&option);

    char cname[50];
    char cphone[12];
    char cemail[20];
    switch(option)
    {
        case 1:
        {
            printf("Enter the name\n");
            scanf(" %[^\n]",cname);
            if(validatename(cname))
            {
                printf("Enter the valid name You Enter wrong name\n");
                return;
            }
            int ret=duplicate(addressBook,cname,"","");//function to check given name is duplicate or not
            if(ret)
            {
                printf("You Entered Name which have already present");

            }
            else
            {
                strcpy(addressBook->contacts[j].name,cname);//to change the name
                printf("You Changed name Succesfully");
            }
            break;
        }
        case 2:
        {
            printf("Enter the Phone\n");
            scanf(" %s",cphone);
            if (validatephone(cphone))
            {
                printf("Enter the valid phone number\n");
                return;
            }
            int ret=duplicate(addressBook,"",cphone,"");
            if(ret)
            {
                printf("Entered phone is already present\n");
            }
            else
            {
                strcpy(addressBook->contacts[j].phone,cphone);
                printf(MAGENTA"You changed Phone suceesfully"RESET);
            }
            break;
        }
        case 3 :
        {
        printf("Enter the email\n");
        scanf(" %[^\n]",cemail);
        if (validateemail(cemail))
        {
            printf("Enter the validate email\n");
            return;
        }
        int ret=duplicate(addressBook,"","",cemail);
        if(ret)
        {
            printf("Entered email was already present\n");
        }
        else
        {
            strcpy(addressBook->contacts[j].email,cemail);
            printf("You changed email successfully\n");
        }
        break;
        }
        default:
        {
            printf("Enter the valid choice: \n");
        }
    }
}
//Logic for delelte Contacts.
void deleteContact(AddressBook *addressBook)
{
    int arrFound[15];
    int foundCount = 0;
    char search[50];

    printf("Enter the contact name to delete: ");
    scanf(" %[^\n]", search);

    // Search matching contacts
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strstr(addressBook->contacts[i].name, search))
        {
            arrFound[foundCount] = i;

            printf("%d. %s\t%s\t%s\n",
                   foundCount + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            foundCount++;
        }
    }

    if(foundCount == 0)
    {
        printf("Contact not found.\n");
        return;
    }

    int choice;

    printf("Enter the index to delete: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > foundCount)
    {
        printf("Invalid index.\n");
        return;
    }

    int deleteIndex = arrFound[choice - 1];

    // Shift contacts
    for(int i = deleteIndex; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf(MAGENTA"Contact deleted successfully.\n"RESET);
}
//Logic for List Contacts.
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    switch(sortCriteria)
    {
    case 1:printf("Sorting by name\n");
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
            }
        }   
    }
    printf("Index NO\tName\t\tPhone\t\tEmail\n");
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf("%d\t\t%s\t\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
    break;

    case 2:printf("Sorting by phone : \n");
    for(int i =0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;

            }
        }
    }
    printf("Index No\tName\t\t\tPhone\t\tEmail\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%d\t\t%s\t\t\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    break;

    case 3:printf("Sorting by email\n");
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=0;j<addressBook->contactCount-i-1;j++)
        {
            if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
            {
                Contact temp=addressBook->contacts[j];
                addressBook->contacts[j]=addressBook->contacts[j+1];
                addressBook->contacts[j+1]=temp;
            }
        }    
    }
    printf("Index NO\tName\t\tPhone\t\t\tEmail\n");
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf("%d\t\t%s\t\t%s\t\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
break;
default :printf("Enter the Valid Choice\n");
}
}
void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
