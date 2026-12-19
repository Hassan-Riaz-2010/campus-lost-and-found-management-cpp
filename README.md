# Campus Lost and Found Management System

A C++ console-based application developed as a semester project to help students and campus staff record, search, and manage lost and found items efficiently.

## Group Members
* **Hassan Riaz**
* **Syed Abdullah**

## Features
* **Report Lost/Found Items:** Log item details including ID, name, category, description, location, and date.
* **Search Records:** Search for specific items by name, ID, or category.
* **View All Items:** Display lists of currently lost, found, or unclaimed items.
* **Claim / Update Status:** Mark items as claimed once returned to their owner.
* **Data Persistence:** Automatically saves and loads records using local text/data files.

## C++ Concepts Used
* Structures / Classes for item modeling
* File Handling (`fstream`) for saving and retrieving records
* Functions and modular menu-driven design
* Arrays / Vectors and string manipulation

## Project Files
* `main.cpp` – Main source code containing program logic and menu interface
* `items.txt` – Data file used to store item records *(generated automatically on first run if not present)*

## How to Compile and Run

### Using Terminal / Command Prompt (GCC)
1. Clone or download this repository.
2. Open a terminal in the project directory and compile the code:
   ```bash
   g++ main.cpp -o lost_and_found
