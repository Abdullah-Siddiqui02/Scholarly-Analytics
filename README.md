
# Scholarly: Student Analytics Engine 🎓

![C++](https://img.shields.io/badge/C++-17-blue.svg) ![Console](https://img.shields.io/badge/Console-UI-orange)

**Scholarly** is a robust C++ application designed to manage student academic records, calculate GPAs dynamically based on streams (Engineering vs. Arts), and provide statistical insights. It features a custom file-based database system and a clean ASCII-based User Interface.

## 🚀 Key Features
* **Polymorphic Grading Engine:** Implements specific grading logic for different streams (Engineering uses divisor 9.5, Arts uses 9.0).
* **Data Persistence:** Custom `Database` class that saves/loads data to `students_db.txt`, ensuring no data loss on exit.
* **Analytics Dashboard:** Instantly computes Class Topper, Average GPA, and Stream Distribution.
* **Beautiful Console UI:** Uses ASCII borders and tables for a professional look.

## 🛠️ System Architecture
The project uses advanced OOP concepts including **Inheritance**, **Polymorphism** (Virtual Functions), and **Encapsulation**.

```mermaid
classDiagram
    class Student {
        <<Abstract>>
        -int id
        -string name
        -float gpa
        +calculateGPA()*
        +serialize()
    }
    class EngineeringStudent {
        +calculateGPA()
    }
    class ArtsStudent {
        +calculateGPA()
    }
    class Database {
        +save()
        +load()
    }
    class Analytics {
        +showTopper()
        +showAverage()
    }
    
    Student <|-- EngineeringStudent
    Student <|-- ArtsStudent
    Database ..> Student : Persists
    Analytics ..> Student : Analyzes
