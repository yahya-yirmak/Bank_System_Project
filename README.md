# Bank System Project (C++)

A console-based banking system built in C++ that demonstrates object-oriented design, file handling, modular screen flow, and core banking operations.

## Overview

This project simulates a real bank management workflow through a terminal interface.  
It includes client management, user management with permissions, transaction operations, and currency tools.

## Key Features

- User login system
- User management (add, update, delete, find, list)
- Permission-based access control
- Client management (add, update, delete, find, list)
- Deposits and withdrawals
- Balance transfer between clients
- Transfer log tracking
- Total balances view
- Currency listing, finding, update, and calculator tools
- Login register tracking

## Project Structure

- `main.cpp`: Application entry point
- `clsMainScreen.h`: Main menu workflow
- `clsLoginScreen.h`: Authentication flow
- `clsBankClient.h`: Client entity and operations
- `clsUser.h`: User entity, permissions, and login register
- `clsTransactionsScreen.h`: Transactions menu
- `clsCurrency.h`: Currency entity and logic
- `Clients.txt`, `Users.txt`, `TransferLog.txt`, `RegisterLogin.txt`, `Currencies.txt`: Data storage files

## Concepts Demonstrated

- Object-Oriented Programming (classes, encapsulation, composition, inheritance)
- Separation of concerns via multiple screen/controller classes
- Persistent storage with text files
- Basic security flow using permission flags
- Multi-module C++ project organization

## Build and Run

Compile and run with your C++ compiler (example with g++):

```bash
g++ -std=c++17 main.cpp -o bank_system
./bank_system
```

On Windows (MinGW):

```bash
g++ -std=c++17 main.cpp -o bank_system.exe
bank_system.exe
```

## Purpose

This project is part of my C++ learning and portfolio work to demonstrate practical software design and implementation skills.
