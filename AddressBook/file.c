#include "file.h"
#include <stdio.h>

void saveContactsToFile(AddressBook *addressBook) {
  FILE *saveFile;
  saveFile = fopen("contacts.txt", "w");
  if (saveFile == NULL) {
    perror("Error opening contacts.txt");
    return;
  }
  fprintf(saveFile, "%d", addressBook->contactCount);
  for (int i = 0; i < addressBook->contactCount; i++) {
    fprintf(saveFile, "\n%s,%s,%s", addressBook->contacts[i].name,
            addressBook->contacts[i].phone, addressBook->contacts[i].email);
  }
  fclose(saveFile);
}

void loadContactsFromFile(AddressBook *addressBook) {
  FILE *contactFilePtr;
  contactFilePtr = fopen("contacts.txt", "r");
  if (contactFilePtr == NULL) {
    perror("Error opening contacts.txt");
    return;
  }
  fscanf(contactFilePtr, "%d\n", &addressBook->contactCount);
  for (int i = 0; i < addressBook->contactCount; i++) {
    fscanf(contactFilePtr, "%[^,],%[^,],%[^\n]\n",
           addressBook->contacts[i].name, addressBook->contacts[i].phone,
           addressBook->contacts[i].email);
  }
  fclose(contactFilePtr);
}
