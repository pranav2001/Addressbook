#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
  char name[50];
  char phone[20];
  char email[30];
} Contact;

typedef struct {
  Contact contacts[MAX_CONTACTS];
  int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(const AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(const AddressBook *addressBook);
void initialize(AddressBook *addressBook);

#endif
