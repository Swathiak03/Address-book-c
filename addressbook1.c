/*Name:Swathi Ajay Kumar
Date:16/08/2026
Batch:ECEP26015D
Description:The address book is designed to manage contact information.It allows users to create,search,edit,delete,list and manage contacts efficiently*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
//Structure to store contact details
struct contact
{
    char name[50];
    char phone[50];
    char email[50];
};
//Structure to store all contacts
struct AddressBook
{
    struct contact c1[100];
    int contactcount;
};
//Function declarations
void createContact(struct AddressBook *addressBook);
void searchContact(struct AddressBook *addressBook);
void listContacts(struct AddressBook *addressBook);
void editContact(struct AddressBook *addressBook);
void deleteContact(struct AddressBook *addressBook);
void saveContact(struct AddressBook *addressBook);
int validateName(char name[]);
int validatePhone(char phone[]);
int validateEmail(char email[]);
int phoneExists(struct AddressBook *addressBook, char phone[]);
int emailExists(struct AddressBook *addressBook, char email[]);

int main()
{
    int choice;
    struct AddressBook addressBook;

    addressBook.contactcount = 0;

    do
    {
        //Display address book menu
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        //Perform operation based on user choice
        switch(choice)
        {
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
                listContacts(&addressBook);
                break;
            case 6:
                saveContact(&addressBook);
                break;    
            case 7:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 7);

    return 0;
}
//To create the contacts
void createContact(struct AddressBook *addressBook)
{
    char name[50];
    char phone[50];
    char email[50];
    //Get and validate name
    while(1)
    {
    printf("\nEnter name: ");
    scanf(" %[^\n]", name);

    if(validateName(name))
        break;
    
    printf("Enter a valid name\n");
    }
    //Get and validate phone number
    while(1)
    {
    printf("Enter phone number: ");
    scanf("%s", phone);

    if(!validatePhone(phone))
    {
        printf("Enter a valid phone number\n");
        continue;
    }
    //check whether phone number already exists
    if(phoneExists(addressBook, phone))
    {
        printf("Phone number already exists\n");
        continue;
    }
    break;
    }
    //Get and validate email
    while(1)
    {
    printf("Enter email: ");
    scanf("%s", email);

    if(!validateEmail(email))
    {
        printf("Enter a valid email\n");
        continue;
    }
    //check whether email already exists
    if(emailExists(addressBook, email))
    {
        printf("Email already exists\n");
        continue;
    }
    break;
    }
    //store contact details in address book
    strcpy(addressBook->c1[addressBook->contactcount].name, name);
    strcpy(addressBook->c1[addressBook->contactcount].phone, phone);
    strcpy(addressBook->c1[addressBook->contactcount].email, email);

    addressBook->contactcount++;//increase contact count

    printf("\nContact created successfully!\n");
}
//Validates the name
int validateName(char name[])
{
    int i;

    for(i = 0; name[i] != '\0'; i++)
    {
        if(!isalpha(name[i]) && name[i] != ' ' && name[i]!='.')
            return 0;
    }

    return 1;
}
//validates the phone number
int validatePhone(char phone[])
{
    int i;

    if(strlen(phone) != 10)//check phone number length
        return 0;

    for(i = 0; phone[i] != '\0'; i++)//check whether all characters are digits
    {
        if(!isdigit(phone[i]))
            return 0;
    }

    return 1;
}
//Validate email address
int validateEmail(char email[])
{
    int i;
    int at = 0;
    int dot = 0;

    for(i = 0; email[i] != '\0'; i++)
    {
        if(email[i] == '@')
            at++;

        if(email[i] == '.')
            dot++;

        if(email[i] == ' ')
            return 0;
    }

    if(at == 1 && dot >= 1)
        return 1;

    return 0;
}
//check whether the entered phone number already exists in address book
int phoneExists(struct AddressBook *addressBook, char phone[])
{
    int i;

    for(i = 0; i < addressBook->contactcount; i++)
    {
        if(strcmp(addressBook->c1[i].phone, phone) == 0)
            return 1;
    }

    return 0;
}
//check whether the entered email already exists in address book
int emailExists(struct AddressBook *addressBook, char email[])
{
    int i;

    for(i = 0; i < addressBook->contactcount; i++)
    {
        if(strcmp(addressBook->c1[i].email, email) == 0)
            return 1;
    }

    return 0;
}
//To display all created contacts
void listContacts(struct AddressBook *addressBook)
{
    int i;

    if(addressBook->contactcount == 0)//check whether address book is empty
    {
        printf("\nAddress Book is empty!\n");
        return;
    }
    //display table heading
    printf("\n-------------------------------------------------------------\n");
    printf("%-5s %-20s %-15s %-25s\n","S.No.", "Name", "Phone", "Email");
    printf("-------------------------------------------------------------\n");
    //dispaly all contact
    for(i = 0; i < addressBook->contactcount; i++)
    {
        printf("%-5d %-20s %-15s %-25s\n",i + 1,addressBook->c1[i].name,addressBook->c1[i].phone, addressBook->c1[i].email);
    }

    printf("-------------------------------------------------------------\n");
}
//To search contact
void searchContact(struct AddressBook *addressBook)
{
    char name[50];
    int i;
    int count = 0;
    int found[100];
    int index;

    printf("\nEnter name to search: ");
    scanf(" %[^\n]", name);
    for(i = 0; i < addressBook->contactcount; i++)// Search for matching names 
    {
        if(strstr(addressBook->c1[i].name, name) != NULL)
        {
            found[count] = i;
            count++;
        }
    }
    if(count == 0)//no contacts found
    {
        printf("\nContact not found\n");
        return;
    }
    printf("\nMatching contacts:\n");//To display only matching names 
    printf("\n");
    printf("%-10s %-30s\n", "Index", "Name");
    printf("\n");

    for(i = 0; i < count; i++)
    {
        printf("%-10d %-30s\n",found[i] + 1,addressBook->c1[found[i]].name);
    }
    printf("\n");
    if(count > 1)//If multiple contacts are found, ask for index 
    {
        printf("Enter index: ");
        scanf("%d", &index);

        //Check whether selected index belongs to search results 
        for(i = 0; i < count; i++)
        {
            if(found[i] == index - 1)
            {
                printf("\nContact found:\n");
                printf("Name  : %s\n",addressBook->c1[index - 1].name);
                printf("Phone : %s\n",addressBook->c1[index - 1].phone);
                printf("Email : %s\n",addressBook->c1[index - 1].email);
                return;
            }
        }

        printf("Invalid index\n");
    }
    else
    {
        // If only one contact found 
        index = found[0];
        printf("\nContact found:\n");
        printf("Name  : %s\n",addressBook->c1[index].name);
        printf("Phone : %s\n",addressBook->c1[index].phone);
        printf("Email : %s\n",addressBook->c1[index].email);
    }
}
//To edit the contact
void editContact(struct AddressBook *addressBook)
{
    char name[50];
    char newName[50];
    char newPhone[50];
    char newEmail[50];

    int i;
    int choice;
    int count = 0;
    int match[100];

    printf("\nEnter name to edit: ");
    scanf(" %[^\n]", name);
    for(i = 0; i < addressBook->contactcount; i++)//find matching contact
    {
        if(strstr(addressBook->c1[i].name, name)!= NULL)
        {
            match[count] = i;
            count++;
        }
    }

    if(count == 0)//no matching contact
    {
        printf("Contact not found!\n");
        return;
    }
    for(i = 0; i < count; i++)//Display matching contacts 
    {
        printf("%d. %s\n", i + 1,addressBook->c1[match[i]].name);
    }

    printf("Enter S.No to edit: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > count)//validate selected number
    {
        printf("Invalid choice\n");
        return;
    }

    i = match[choice - 1];T//To get actual contact index

    printf("Enter new name: ");//enter new name
    scanf(" %[^\n]", newName);

    while(!validateName(newName))//validate new name
    {
        printf("Enter valid name: ");
        scanf(" %[^\n]", newName);
    }

    printf("Enter new phone: ");//enter new phone
    scanf("%s", newPhone);

    while(!validatePhone(newPhone))//validate new phone
    {
        printf("Enter valid phone: ");
        scanf("%s", newPhone);
    }

    printf("Enter new email: ");//enter new email
    scanf("%s", newEmail);

    while(!validateEmail(newEmail))//validate new email
    {
        printf("Enter valid email: ");
        scanf("%s", newEmail);
    }
    //update contact details
    strcpy(addressBook->c1[i].name, newName);
    strcpy(addressBook->c1[i].phone, newPhone);
    strcpy(addressBook->c1[i].email, newEmail);

    printf("Contact updated successfully!\n");
}
//To delete the contact created
void deleteContact(struct AddressBook *addressBook)
{
    char name[50];
    int i, j;
    int count = 0;
    int found[100];
    int index;

    printf("\nEnter name to delete: ");
    scanf(" %[^\n]", name);
    for(i = 0; i < addressBook->contactcount; i++)//find matching names
    {
        if(strstr(addressBook->c1[i].name, name) != NULL)
        {
            found[count] = i;
            count++;
        }
    }

    if(count == 0)//No contact found
    {
        printf("Contact not found\n");
        return;
    }
    if(count > 1)//If multiple names are found 
    {
        printf("\nMatching contacts:\n");

        for(i = 0; i < count; i++)
        {
            printf("%d. %s\n",found[i] + 1,addressBook->c1[found[i]].name);
        }

        printf("Enter index: ");
        scanf("%d", &index);
        for(i = 0; i < count; i++)//check selected index
        {
            if(found[i] == index - 1)
                break;
        }

        if(i == count)
        {
            printf("Invalid index\n");
            return;
        }
    }
    else
    {
        index = found[0] + 1;
    }
    for(j = index - 1;j < addressBook->contactcount - 1;j++)// shift contacts to the left after deletion
    {
        addressBook->c1[j] = addressBook->c1[j + 1];
    }

    addressBook->contactcount--;//decreasing contact count

    printf("Contact deleted successfully!\n");
}
//Save all contacts into a text file
void saveContact(struct AddressBook *addressBook)
{
    FILE *fp;
    int i;
    fp = fopen("contacts.txt", "w");//open file in write mode
    if(fp == NULL)
    {
        printf("Unable to save contacts\n");
        return;
    }
    for(i = 0; i < addressBook->contactcount; i++)//write all contacts into the file
    {
        fprintf(fp, "%s,%s,%s\n",addressBook->c1[i].name,addressBook->c1[i].phone,addressBook->c1[i].email);
    }
    fclose(fp);//close the file
    printf("Contacts saved successfully!\n");
}
