# Bank Management System

This project is a simple **Bank Management System** implemented in C++ (C++14). It provides a console-based interface for managing bank clients and their transactions. The system is designed for educational purposes and demonstrates basic file handling, data validation, and menu-driven programming in C++.

## Features

- **List Clients:** View all clients with their account details and balances.
- **Add Client:** Add new clients with validation for account number, PIN, name, phone, and balance.
- **Delete Client:** Remove a client after confirmation.
- **Update Client:** Edit client details.
- **Find Client:** Search for a client by account number.
- **Transactions:**
  - **Deposit:** Add money to a client’s account.
  - **Withdraw:** Subtract money from a client’s account (with balance check).
  - **Show All Balances:** List all clients and their current balances.
- **Data Persistence:** All client data is stored in a text file (`clein.txt`) for persistence between sessions.
- **Date Tracking:** Each client record includes the date of the last update.

# How It Works

- The program uses a menu-driven interface for navigation.
- Client data is stored as lines in a text file, with fields separated by `//`.
- Input validation ensures data integrity (e.g., phone numbers, PIN codes).
- All operations (add, update, delete, transaction) update the file accordingly.

# File Structure

- **Bank Mangment system.cpp**: Main source code file containing all logic.
- **clein.txt**: Data file storing client records (auto-created if not present).

# Getting Started

1. **Compile:** Use any C++14-compatible compiler (e.g., Visual Studio 2022).
2. **Run:** Execute the compiled program. The main menu will guide you through all available operations.

## Notes

- The code is written for clarity and educational demonstration, not for production use.
- Console output is in English, with some minor spelling inconsistencies for demonstration purposes.
- No external libraries are required beyond the C++ Standard Library.

Feel free to contribute or modify the project for your own learning!

