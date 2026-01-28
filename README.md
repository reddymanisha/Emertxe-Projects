# 📒 ADDRESS BOOK PROJECT

## 🧩 Introduction
The **Address Book Project** is a console-based application written in **C language** that helps manage and store personal contact details such as **names, phone numbers, and email addresses**.It provides features to **create, search, edit, delete, and list contacts**.  
    This project demonstrates the use of **file handling**, **structures**, and **modular programming** in C.

---

## 🎯 Objective
The main objective of this project is to implement a contact management system that:
- Stores contacts permanently using file handling
- Demonstrates modular programming in C
- Applies real-world use of functions, structures, and I/O operations

---

## 🧾 Features of Address Book
- Create, search, edit, and delete contacts  
- Save and load contacts from `contacts.csv`  
- List contacts sorted by Name, Phone, or Email  
- Console-based interface with error handling  
- Exit safely after saving data  

---

## ⚙️ System Requirements
- **Language:** C  
- **Compiler:** GCC  
- **IDE:** Visual Studio Code 
- **Operating System:** Ubuntu (Linux)

---

## 🏗️ Project Structure

```
AddressBook-NewDesign/
├── a.out           # compiled output
├── contact.c       # functions for contacts
├── contact.h       # contact structure and declarations
├── contacts.csv    # persistent storage
├── file.c          # file handling functions
├── file.h          # header for file.c
├── main.c          # main driver with menu
├── validate.c      # input validation functions
└── README.md       # project documentation
 ```           
    
---

## 💻 How to Run

1. **Compile the code:**

```bash   
gcc *.c
```   
2. **Run the executable:**

```bash   
./a.out
```   

---

## ⚙️ How It Works
1. When the program starts, it loads existing contacts from `contacts.csv`.  
2. The user is presented with a **menu** to choose operations:
   - Create Contact
   - Search Contact
   - Edit Contact
   - Delete Contact
   - List All Contacts
   - Save & Exit
3. Based on the user's choice, the program performs the corresponding operation.  
4. All updates are saved in the CSV file before exiting.  

---

## 🖥️ Sample Output

### Creating a Contact
```
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
Enter your choice: 1
Name: ABCDEF
Number: 1596324875
Email: abcdef@gmail.com
Contact created  successfully!
```
---

## 🚀 Future Enhancements
- Support multiple phone numbers and email addresses per contact    
- Add simple backup and restore functionality for contacts  
- Implement additional features like contact grouping or favorites

---

## 👩‍💻 Author
Gaddam Manisha  
Trainee in Embedded C at Emertxe Institute.  
Department of ECE, JCT College of Engineering and Technology, Coimbatore, Tamil Nadu.

---

## 📚 References
- [Wikipedia – Address Book](https://en.wikipedia.org/wiki/Address_book)  