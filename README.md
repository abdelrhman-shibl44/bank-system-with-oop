# Bank System With OOP

## Project Overview

This project is a console-based banking system written in C++ using Object-Oriented Programming principles.
It supports:

- User login with limited attempts
- Client management (list, add, update, delete, find)
- Transactions (deposit, withdraw, transfer, total balances)
- User management (for admins)
- Login register logs and transfer logs
- Permission-based access control

The application starts from main.cpp and keeps showing the login screen until the user exceeds the allowed failed attempts.

## How The System Works

### 1. Application Flow

1. Program starts in main.cpp.
2. Login screen validates username and password from Users.txt.
3. On success, current user is stored globally.
4. Main menu appears.
5. User selects features based on granted permissions.
6. Data is loaded from and saved to text files.

### 2. Data Storage

The project uses plain text files as a simple database:

- Clients.txt: stores bank client records
- Users.txt: stores system users and their permissions
- registerLoginLog.txt: stores login history
- transferLogs.txt: stores transfer history

### 3. Permission Model

Permissions are represented as bit flags in clsUser:

- P_LIST_CLIENTS = 1
- P_ADD_CLIENTS = 2
- P_DELETE_CLIENTS = 4
- P_UPDATE_CLIENTS = 8
- P_FIND_CLIENTS = 16
- P_TRANSACTIONS = 32
- P_MANAGE_USERS = 64
- P_LOGIN_LOGS = 128
- P_TRANSFER_LOGS = 256
- ALL_P = -1

Access checks are performed through the screen layer before opening sensitive operations.

## OOP Design In This Project

### Core classes

- clsPerson: base class for shared person information
- clsUser: system user model, authentication and permissions
- clsBankClient: bank client model and transaction operations
- clsScreen: shared UI behavior (headers, access checks)
- Feature screens: isolated classes per use case (clients, users, transactions, login)

### OOP Concepts Applied

- Encapsulation: business logic is kept inside model classes
- Inheritance: clsUser inherits from clsPerson
- Separation of concerns: models and UI screens are separated
- Reusability: shared helpers for validation, date/time, and string operations

## What I Learned As A Developer

### 1. Designing with separation of responsibilities

I learned to split the app into:

- Models for business rules and file persistence
- Screens for user interaction and navigation
- Utility libraries for common helper logic

This keeps each class easier to read and modify.

### 2. Implementing role-based access control

I learned how to:

- Define permissions as bit flags
- Check access rights using bitwise operations
- Protect menu entries and actions based on user role

This is a practical introduction to authorization design in real systems.

### 3. Building a menu-driven console architecture

I learned how to structure nested menus with clear navigation:

- Login menu
- Main menu
- Sub-menus for transactions and user management

I also learned how to return to previous menus safely after each operation.

### 4. Working with file-based persistence

I learned to:

- Serialize and deserialize object data to text lines
- Keep a stable delimiter format
- Update and rewrite records for add/update/delete operations

This provided a strong foundation before moving to SQL databases.

### 5. Handling maintainability during refactors

While organizing folders and screens, I learned that:

- Include paths must be updated carefully after moving files
- Relative include mistakes are a common source of compile failures
- A quick full build after refactor helps catch path errors early

## How To Build And Run

From the project root:

    g++ main.cpp -I"F:/dDrive/oop-libs" -o main
    .\main

If main.exe is already running, stop the process first, then rebuild.

## Suggested Next Improvements

- Replace text files with a relational database
- Add unit tests for models and permission checks
- Hide or encrypt sensitive fields in logs
- Improve error handling and input validation messages
- Add a central include strategy to reduce relative path complexity

## Project Goal

This project demonstrates practical OOP in C++ through a real, multi-feature console application that combines authentication, authorization, CRUD operations, and transaction workflows.
