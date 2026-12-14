# 🚦 Traffic Violation & Challan Processor (P55)

A C++ console-based application designed to manage traffic violations and generate challans automatically. The system calculates fines based on violation types, applies repeat-offender penalties, and stores challan records in a text file.

## 📌 Project Overview

The Traffic Violation & Challan Processor is a mini project developed using C++ and Object-Oriented Programming (OOP) concepts.

It manages three types of traffic violations:
- Signal Jumping
- Over-Speeding
- Driving Without Helmet

The system automatically calculates fines, tracks repeat offenders, saves challan records, and allows users to search challans using vehicle registration numbers.

## ✨ Features

- Generate new traffic challans.
- Support for three different violation types.
- Automatic fine calculation.
- Double fine for repeat offenders of the same violation.
- Separate static counters for each violation type.
- Permanent challan storage using file handling.
- Search challans by vehicle number.
- Display all stored challan records.
- Exception handling for invalid inputs and file errors.
- Restore repeat-offender counters when the program restarts.

## 💰 Fine Structure

| Violation Type | First Offense | Repeat Offense |
|---|---:|---:|
| Signal Jumping | ₹1,000 | ₹2,000 |
| Over-Speeding | ₹2,000 | ₹4,000 |
| No Helmet | ₹500 | ₹1,000 |

**Note:** Repeat fine is double the base fine for subsequent offenses of the same type by the same vehicle.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Compiler:** GCC / MinGW
- **IDE:** Visual Studio Code / Code::Blocks
- **Storage:** Text File (`challans.txt`)

## 🧠 OOP Concepts Implemented

| Concept | Implementation |
|---|---|
| Inheritance | Derived violation classes inherit from Violation |
| Polymorphism | Runtime polymorphism using base class pointer |
| Virtual Functions | `fine()` and `getType()` |
| Function Overriding | Each derived class implements its own fine calculation |
| Abstract Class | Violation base class |
| Constructors | Initialize vehicle and owner information |
| Static Members | Maintain repeat-offender counters |
| Encapsulation | Protected and private data members |

## 📂 Project Structure

```text
Traffic-Violation-Challan-Processor/
│
├── main.cpp
├── challans.txt
└── README.md
```

## ▶️ How to Run

### Step 1: Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

### Step 2: Open the Project Folder

```bash
cd Traffic-Violation-Challan-Processor
```

### Step 3: Compile the Program

```bash
g++ main.cpp -o challan -std=c++17
```

### Step 4: Run the Program

**Windows:**
```bash
challan.exe
```

**Linux / macOS:**
```bash
./challan
```

## 📋 Application Menu

```text
====================================
  TRAFFIC VIOLATION & CHALLAN SYSTEM
====================================
1. Generate New Challan
2. Search Challan by Vehicle Number
3. Display All Challans
4. Exit
====================================
Enter Your Choice:
```

## 📁 File Handling

The application uses `challans.txt` to store challan records permanently.

Each record contains:

- Vehicle Number
- Owner Name
- Violation Type
- Fine Amount
- Date and Time

The file is opened in append mode (`ios::app`) so existing records are not overwritten.

## ⚠️ Exception Handling

The project handles:
- Invalid menu choices.
- Invalid vehicle number and owner name inputs.
- Invalid violation selections.
- File opening errors.
- File writing errors.

## 🎯 Project Objectives

1. Understand Object-Oriented Programming in C++.
2. Implement inheritance and runtime polymorphism.
3. Understand static data members.
4. Implement file handling for permanent storage.
5. Handle runtime errors using exception handling.
6. Develop a practical console-based management application.

## 🚀 Future Enhancements

- Online challan payment integration.
- Admin login and authentication.
- Database integration using MySQL.
- Graphical User Interface (GUI).
- Traffic camera integration.
- Unique challan ID generation.
- PDF challan receipt generation.

## 👨‍💻 Author

**Developed as a C++ Mini Project**

**Project ID:** P55

**Project Name:** Traffic Violation & Challan Processor

## 📜 License

This project is created for
