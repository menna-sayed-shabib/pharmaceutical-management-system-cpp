# Pharmaceutical Management System (C++ OOP)
Console-based Pharmaceutical Management System developed in C++ using Object-Oriented Programming (OOP) principles.
Academic project developed during my second-semester in Computer Science ( Faculty of Computers and Artificial Intelligence ), completed with distinction.

## Features
- Add tablets, syrups, and medical equipment to inventory
- Display all products with color-coded console output
- Search products by ID and update prices
- Apply a global discount using a friend function
- View total stock count and clear the console
- Error handling with try/catch and Windows MessageBox alerts

## OOP Concepts Applied
- Classes & Objects (`Product`, `Medicine`, `Tablet`, `Syrup`, `MedicalEquipment`, `PharmacySystem`)
- Inheritance & Polymorphism (`virtual display()`, virtual destructor, base-class pointers)
- Encapsulation & `friend` function (`applyDiscount`)
- Operator overloading (`operator+` in `Medicine`)
- Exception handling (`try`/`catch`)

## Project Structure
- `pharmacy_system.cpp` — single-file Windows console application (uses `<windows.h>`)

## How to Run (Windows)
Compile pharmacy_system.cpp using a C++ compiler on Windows (such as MSVC cl or MinGW g++) and run the generated executable.

## Screenshots

![Add Tablet](add-tablet.png)

![Inventory Output](inventory-output.png)
