# Address Book Management System in C

## 1. Project Overview

The **Address Book Management System** is a menu-driven console application developed using the C programming language. It allows users to manage contact information by performing basic CRUD (Create, Read, Update, Delete) operations.

The application stores contact details such as Name, Phone Number, and Email Address using structures and arrays. It provides options to add, search, edit, delete, and list contacts.

The project focuses on implementing fundamental C programming concepts, including structures, arrays, pointers, functions, string handling, input validation, and modular programming.

## 2. Features

- **Add Contact:** Add new contacts with name, phone number, and email address.
- **Search Contact:** Search for contacts using Name, Phone Number, or Email Address.
- **Edit Contact:** Modify the details of an existing contact.
- **Delete Contact:** Remove an existing contact from the address book.
- **List Contacts:** Display all stored contacts in a tabular format.
- **Input Validation:** Validate user inputs to maintain data consistency.
- **Duplicate Checking:** Prevent duplicate phone numbers and email addresses.
- **Multiple Search Results:** Display all matching contacts when multiple contacts share the same name.
- **Contact Selection:** Allow users to select a specific contact when multiple search results are returned.

## 3. Technologies and Concepts Used

| Category | Concepts / Functions |
|---|---|
| Programming Language | C |
| Data Structures | Structures (`struct`), Arrays |
| Memory Management | Static memory allocation |
| Pointers | Structure pointers, Pointer dereferencing |
| String Handling | `strcmp()`, `strcpy()`, `strlen()`, `strcspn()`, `tolower()` |
| Input / Output | `printf()`, `scanf()`, `fgets()` |
| Modular Programming | User-defined functions, Header files |
| Validation | Conditional statements, Loops, String comparison |
| Compilation | GCC Compiler |
| Version Control | Git and GitHub |

## 4. Project Structure

```text
AddressBook/
│
├── main.c
├── addressbook.c
├── addressbook.h
├── database.csv
├── README.md
└── Makefile
```

### File Description

- **main.c:** Contains the main function and menu-driven interface. It handles user choices and calls the corresponding address book operations.
- **addressbook.c:** Contains the implementation of contact management functions such as adding, searching, editing, deleting, and listing contacts.
- **addressbook.h:** Contains structure definitions, function prototypes, and necessary header inclusions.
- **database.csv:** Stores contact information for persistent storage, if file-based saving and loading are implemented.
- **Makefile:** Automates compilation of the project.
- **README.md:** Contains project documentation and execution instructions.

## 5. Data Structures Used

### Contact Structure

```c
struct Contact
{
    char name[50];
    char phone[15];
    char email[50];
};
```

Each contact is represented using a structure containing three character arrays.

**Why Structures?**

Structures allow logically related information of different fields to be grouped into a single user-defined data type.

Alternative approaches:
- Separate arrays for names, phone numbers, and emails (Parallel Arrays).
- Dynamically allocated linked lists.

A structure-based approach was selected because it keeps related contact information together and makes accessing and modifying individual records easier.

### AddressBook Structure

```c
struct AddressBook
{
    struct Contact contacts[100];
    int contactCount;
    int index_record[100];
    int ir_size;
};
```

- `contacts[100]`: Stores a maximum of 100 contact records.
- `contactCount`: Maintains the current number of contacts.
- `index_record[100]`: Stores the actual array indexes of contacts matching a search query.
- `ir_size`: Stores the number of matching search results.

**Why index_record and ir_size?**

When searching by name, multiple contacts may have the same name. Instead of storing or copying entire contact structures, the application stores only the indexes of matching records.

For example:

```text
contacts[0] = Rahul
contacts[1] = Kiran
contacts[2] = Rahul
contacts[3] = Arun
contacts[4] = Rahul
```

Searching for Rahul produces:

```text
index_record[0] = 0
index_record[1] = 2
index_record[2] = 4

ir_size = 3
```

This allows the application to display multiple results and select a particular contact for editing or deletion.

## 6. Functional Implementation

### 6.1 Add Contact

Adds a new contact to the address book.

Implementation:
1. Check whether the address book has reached its maximum capacity.
2. Accept the contact name, phone number, and email address.
3. Validate the entered information.
4. Check for duplicate phone numbers and email addresses.
5. Store the contact in the next available array position.
6. Increment `contactCount`.

### 6.2 Search Contact

Searches for existing contacts using one of three fields:

- Name
- Phone Number
- Email Address

Implementation:
1. Ask the user to select a search criterion.
2. Accept the corresponding search value.
3. Iterate through the contacts array.
4. Compare the search value with the corresponding contact field using `strcmp()`.
5. Store matching contact indexes in `index_record[]`.
6. Increment `ir_size` for every matching contact.
7. Display all matching contacts.

**Why use Linear Search?**

Linear search checks each contact sequentially until all possible matches have been examined.

Since the address book has a maximum capacity of 100 contacts, linear search is simple, easy to implement, and sufficiently efficient.

### 6.3 Edit Contact

Modifies an existing contact.

Implementation:
1. Call `search_contact()` to identify matching contacts.
2. Use `ir_size` to determine the number of matching contacts.
3. If only one contact is found, select it directly.
4. If multiple contacts are found, ask the user to select the desired contact.
5. Retrieve its actual array index using:

```c
index = addressBook->index_record[choice - 1];
```

6. Modify the selected contact's information.
7. Apply validation and duplicate checking before accepting changes.

**Why reuse search_contact()?**

Instead of implementing another independent search algorithm, the edit operation reuses the existing search functionality.

This avoids unnecessary code duplication and makes the application easier to maintain.

### 6.4 Delete Contact

Removes a selected contact from the address book.

Implementation:
1. Search for the contact.
2. Identify the correct contact using the stored matching indexes.
3. Confirm the deletion if required.
4. Shift subsequent contact records one position to the left.
5. Decrement `contactCount`.

Example:

Before deletion:

```text
contacts[0] = Rahul
contacts[1] = Kiran
contacts[2] = Arun
contacts[3] = Amal
```

After deleting Kiran:

```text
contacts[0] = Rahul
contacts[1] = Arun
contacts[2] = Amal
```

**Why shift array elements?**

Arrays store elements in contiguous memory locations. When a record is deleted, shifting subsequent elements maintains continuous storage and avoids empty gaps between valid records.

### 6.5 List Contacts

Displays all available contacts.

Implementation:
1. Check whether the address book is empty.
2. Iterate through the contacts array from index `0` to `contactCount - 1`.
3. Display each contact in a formatted table.

## 7. Algorithms and Techniques

| Operation | Technique | Time Complexity |
|---|---|---|
| Add Contact | Array insertion at end | O(1), excluding validation |
| Search Contact | Linear Search | O(n) |
| Edit Contact | Linear Search + Array access | O(n) |
| Delete Contact | Linear Search + Array shifting | O(n) |
| List Contacts | Array Traversal | O(n) |
| Duplicate Checking | Linear Search | O(n) |

Here, `n` represents the number of stored contacts.

## 8. Input Validation

Input validation ensures that the application accepts valid and consistent contact information.

Examples of validation:
- Checking whether the phone number contains the required number of digits.
- Validating email address format.
- Preventing duplicate phone numbers.
- Preventing duplicate email addresses.
- Checking array capacity before inserting a new contact.
- Handling invalid menu choices.

Validation helps prevent incorrect records and maintains data integrity.

## 9. Compilation and Execution

### Using GCC

Compile the project:

```bash
gcc main.c addressbook.c -o addressbook
```

Run the executable:

```bash
./addressbook
```

### Using Makefile

Compile:

```bash
make
```

Run:

```bash
./addressbook
```

Clean generated object files and executable:

```bash
make clean
```

## 10. Sample Menu

```text
===== ADDRESS BOOK MENU =====

1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List Contacts
6. Exit

Enter your choice:
```

## 11. Challenges Faced and Learnings

### 1. Managing Multiple Search Results

**Challenge:** Searching by name could return multiple contacts with the same name. Selecting and modifying the correct record required maintaining the relationship between search results and the original contacts array.

**Learning:** Understood how to store array indexes separately using `index_record[]` and track the number of matches using `ir_size`.

### 2. Implementing Contact Validation

**Challenge:** Preventing invalid phone numbers, malformed email addresses, and duplicate contact information required additional checks before storing or modifying records.

**Learning:** Improved understanding of string manipulation, conditional logic, loops, and validation techniques in C.

### 3. Editing and Deleting Array Records

**Challenge:** Modifying a particular contact required identifying its actual array position, while deleting a contact required shifting subsequent records without losing data.

**Learning:** Gained practical experience with array indexing, structure manipulation, pointers, and sequential memory organization.

## 12. Key Learnings

Through this project, I gained practical experience in:

- Designing and implementing menu-driven applications in C.
- Using structures to organize related data.
- Managing multiple records using arrays.
- Passing structures through pointers to user-defined functions.
- Implementing CRUD operations.
- Performing linear searches and handling multiple matching records.
- Manipulating strings and validating user input.
- Understanding array insertion, deletion, and shifting.
- Writing modular and reusable code using header and source files.
- Compiling and debugging multi-file C applications.

## 13. Future Improvements

- Replace fixed-size arrays with dynamically allocated memory.
- Implement linked lists for flexible contact management.
- Add persistent storage using file handling.
- Implement sorting contacts alphabetically.
- Introduce case-insensitive name searching.
- Improve input handling using `fgets()`.
- Implement more robust email and phone validation.
- Add a graphical user interface.

## 14. Conclusion

The Address Book Management System provided hands-on experience with fundamental C programming concepts through a practical application.

The project strengthened my understanding of structures, arrays, pointers, string manipulation, modular programming, searching algorithms, and CRUD operations.

It also demonstrated how fundamental programming concepts can be combined to build a functional, organized, and maintainable application.

---

**Developed using:** C Programming Language  
**Compiler:** GCC  
**Project Type:** Console-Based Application  
**Domain:** Contact Management System
