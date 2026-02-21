#include "contact.h"
#include "file.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int phoneDup(char *phone, AddressBook *addressbook) {
  for (int i = 0; i < addressbook->contactCount; i++) {
    if (strcmp(phone, addressbook->contacts[i].phone) == 0) {
      return 1;
    }
  }
  return 0;
}

int validateEmail(char *email) {
  int atPos = -1;
  int dotPos = -1;
  int len = strlen(email);

  for (int i = 0; i < len; i++) {
    if (email[i] == '@') {
      if (atPos != -1) {
        return 0;
      }
      atPos = i;
    }
  }
  if (atPos == 0 || atPos == len - 1 || atPos == -1) {
    return 0;
  }

  for (int i = len - 1; i > atPos; i--) {
    if (email[i] == '.') {
      dotPos = i;
      break;
    }
  }
  if (dotPos == -1 || dotPos == atPos + 1 || dotPos == len - 1) {
    return 0;
  }

  char *substr = email + dotPos;
  if (strcmp(substr, ".com")) {
    return 0;
  }
  return 1;
}

int emailDup(char *email, AddressBook *addressbook) {

  for (int i = 0; i < addressbook->contactCount; i++) {
    if (strcmp(email, addressbook->contacts[i].email) == 0) {
      return 1;
    }
  }
  return 0;
}

void listContacts(const AddressBook *addressBook) {
  printf("****Contacts****\n");

  for (int i = 0; i < addressBook->contactCount; i++) {
    printf("%s %s %s \n", addressBook->contacts[i].name,
           addressBook->contacts[i].phone, addressBook->contacts[i].email);
  }
}

void initialize(AddressBook *addressBook) {
  addressBook->contactCount = 0;

  loadContactsFromFile(addressBook);
}

void createContact(AddressBook *addressBook) {
  char name[50], phoneno[20], email[30];
  char doContinue;
  printf("\n****Create Contact****\n");
  do {
    printf("\nEnter name : ");
    scanf(" %49[^\n]", name);
    int phoneValid = 0;

    int validEmail = 0;
    do {
      printf("\nEnter phone number : ");
      scanf(" %19[^\n]", phoneno);
      if (strlen(phoneno) != 10) {
        printf("Phone number has to be 10 digits");
      } else if (phoneDup(phoneno, addressBook)) {
        printf("\nA contact with this phone number already exists:");
      } else {
        phoneValid = 1;
      }
    } while (phoneValid == 0);
    do {
      printf("\nEnter email id : ");
      scanf(" %29[^\n]", email);
      if (!validateEmail(email)) {
        printf("Invalid email format");
      } else if (emailDup(email, addressBook)) {
        printf("\nA contact with this email id already exists:");
      } else {
        validEmail = 1;
      }
    } while (validEmail == 0);
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phoneno);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    (addressBook->contactCount)++;
    printf("Do you want to create another contact(Y/N) : ");
    scanf(" %c", &doContinue);
  } while (doContinue != 'N');
}

void searchContact(const AddressBook *addressBook) {
  int option;
  char name[50], phoneno[20], email[30], doContinue;
  do {
    printf("\n****Search Contact****\n");
    printf("Search contact by : ");
    printf("\n1. Name \n2. Phone no \n3. Email id\n");
    printf("Enter your choice : ");
    scanf("%d", &option);
    switch (option) {
    case 1: {
      printf("Enter name : ");
      scanf(" %49[^\n]", name);
      int flag = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(name, addressBook->contacts[i].name) == 0) {
          flag = 1;
          printf("\nName: %s\nPhoneno: %s\nEmail :%s\n",
                 addressBook->contacts[i].name, addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
        }
      }
      if (!flag) {
        printf("\nName not found");
      }
      break;
    }
    case 2: {
      printf("\nEnter phone number : ");
      scanf(" %19[^\n]", phoneno);
      int flag = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(phoneno, addressBook->contacts[i].phone) == 0) {
          flag = 1;
          printf("\nName: %s\nPhoneno: %s\nEmail :%s\n",
                 addressBook->contacts[i].name, addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
        }
      }
      if (!flag) {
        printf("\nPhone number not found");
      }
      break;
    }
    case 3: {
      printf("Enter email id : ");
      scanf(" %29[^\n]", email);
      int flag = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(email, addressBook->contacts[i].email) == 0) {
          flag = 1;
          printf("\nName: %s\nPhoneno: %s\nEmail :%s\n",
                 addressBook->contacts[i].name, addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
        }
      }
      if (!flag) {
        printf("\nEmail is not found");
      }
      break;
    }
    default:
      printf("\nYou have entered a wrong option:");
      break;
    }
    printf("\nDo you want to continue(Y/N): ");
    scanf(" %c", &doContinue);
  } while (doContinue != 'N');
}

void editHelper(AddressBook *addressBook, int index) {
  int editOption;
  char name[50], phoneno[20], email[30];
  printf("\nWhat would you like to edit: ");
  printf("\n1. Name\n2. Phone no\n3. Email\n4. All details");
  printf("\nEnter your choice: ");
  scanf("%d", &editOption);
  switch (editOption) {
  case 1: {
    /* code */
    printf("Enter new name : ");
    scanf(" %49[^\n]", name);
    strcpy(addressBook->contacts[index].name, name);
    printf("%s %s %s", addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);
    break;
  }
  case 2: {
    printf("Enter new phone number : ");
    scanf(" %19[^\n]", phoneno);
    strcpy(addressBook->contacts[index].phone, phoneno);
    printf("%s %s %s", addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);
    break;
  }
  case 3: {
    printf("Enter new email id : ");
    scanf(" %29[^\n]", email);
    strcpy(addressBook->contacts[index].email, email);
    printf("%s %s %s", addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);
    break;
  }
  case 4: {
    printf("Enter new name : ");
    scanf(" %49[^\n]", name);
    printf("Enter new phone number : ");
    scanf(" %19[^\n]", phoneno);
    printf("Enter the new email id : ");
    scanf(" %29[^\n]", email);
    strcpy(addressBook->contacts[index].name, name);
    strcpy(addressBook->contacts[index].phone, phoneno);
    strcpy(addressBook->contacts[index].email, email);
    printf("%s %s %s", addressBook->contacts[index].name,
           addressBook->contacts[index].phone,
           addressBook->contacts[index].email);
    break;
  }
  default:
    printf("Incorrect option");
    break;
  }
}
void deleteHelper(AddressBook *addressBook, int index) {

  for (int j = index; j < addressBook->contactCount - 1; j++) {
    addressBook->contacts[j] = addressBook->contacts[j + 1];
  }
  (addressBook->contactCount)--;
  printf("\n Contact has been deleted");
}
void editContact(AddressBook *addressBook) {
  int searchOption;
  int editOption;
  char name[50], phoneno[20], email[30], doContinue;
  int index = -1;
  printf("\n****Edit Contact****\n");
  do {
    printf("Search contact by : ");
    printf("\n1. Name \n2. Phone no \n3. Email id\n");
    printf("Enter your choice : ");
    scanf("%d", &searchOption);
    switch (searchOption) {
    case 1: {
      printf("Enter name :");
      scanf(" %49[^\n]", name);
      int flag = 0;
      int searchCount = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(name, addressBook->contacts[i].name) == 0) {
          flag = 1;
          searchCount++;
          printf("\n%d.%s %s %s", i, addressBook->contacts[i].name,
                 addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
          if (searchCount == 1) {
            index = i;
          }
        }
      }
      if (flag) {
        if (searchCount > 1) {
          printf("\nWhich contact would you like to edit(Provide the serial "
                 "number): ");
          scanf("%d", &index);
        }
        editHelper(addressBook, index);
      } else {
        printf("\nName not found");
      }
      break;
    }
    case 2: {
      printf("Enter phone number :");
      scanf(" %19[^\n]", phoneno);
      int flag = 0;
      int searchCount = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(phoneno, addressBook->contacts[i].phone) == 0) {
          flag = 1;
          printf("\n%d.%s %s %s", i, addressBook->contacts[i].name,
                 addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
          index = i;
          break;
        }
      }
      if (flag) {
        editHelper(addressBook, index);
      } else {
        printf("\nPhone number not found");
      }
      break;
    }
    case 3: {
      printf("Enter email id:");
      scanf(" %29[^\n]", email);
      int flag = 0;
      int searchCount = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(email, addressBook->contacts[i].email) == 0) {
          flag = 1;
          printf("\n%d.%s %s %s", i, addressBook->contacts[i].name,
                 addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
          index = i;
          break;
        }
      }
      if (flag) {
        editHelper(addressBook, index);
      } else {
        printf("\nEmail not found");
      }
      break;
    }
    default:
      printf("\nIncorrect option: ");
      break;
    }
    printf("\nDo you want to continue(Y/N): ");
    scanf(" %c", &doContinue);
  } while (doContinue != 'N');
}

void deleteContact(AddressBook *addressBook) {
  char name[50], phoneno[20], email[30], doContinue;
  int searchOption;
  int index = -1;
  printf("\n****Delete Contact****");
  do {

    printf("\nSearch contact by : ");
    printf("\n1. Name \n2. Phone no \n3. Email id\n");
    printf("Enter your choice : ");
    scanf("%d", &searchOption);
    switch (searchOption) {
    case 1: {
      printf("Enter name :");
      scanf(" %49[^\n]", name);
      int flag = 0;
      int searchCount = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(name, addressBook->contacts[i].name) == 0) {
          flag = 1;
          searchCount++;
          printf("\n%d.%s %s %s", i, addressBook->contacts[i].name,
                 addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
          if (searchCount == 1) {
            index = i;
          }
        }
      }
      if (flag) {
        if (searchCount > 1) {
          printf("\nWhich contact would you like to delete(Provide the serial "
                 "number): ");
          scanf("%d", &index);
        }
        deleteHelper(addressBook, index);
      }

      else {
        printf("\n Name not found");
      }
      break;
    }
    case 2: {
      printf("Enter phone number :");
      scanf(" %19[^\n]", phoneno);
      int flag = 0;
      int searchCount = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(phoneno, addressBook->contacts[i].phone) == 0) {
          flag = 1;
          printf("\n%s %s %s", addressBook->contacts[i].name,
                 addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
          index = i;
          break;
        }
      }
      if (flag) {
        deleteHelper(addressBook, index);

      }

      else {
        printf("\nphone number not found");
      }
      break;
    }
    case 3: {
      printf("\nEnter email id:");
      scanf(" %29[^\n]", email);
      int flag = 0;
      int searchCount = 0;
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(email, addressBook->contacts[i].email) == 0) {
          flag = 1;
          printf("\n%s %s %s", addressBook->contacts[i].name,
                 addressBook->contacts[i].phone,
                 addressBook->contacts[i].email);
          index = i;
        }
      }
      if (flag) {
        deleteHelper(addressBook, index);

      }

      else {
        printf("\n Email not found");
      }
      break;
    }
    default:
      printf("\n Incorrect option");
      break;
    }
    printf("\nDo you want to continue(Y/N)");
    scanf(" %c", &doContinue);
  } while (doContinue != 'N');
}
