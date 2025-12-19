

# File Encryption System in C

## 📌 Project Overview

Data security is a critical aspect of the modern digital era. This project implements a file encryption and decryption system using the C programming language to provide secure data transfer and storage. It specifically uses a binary-safe XOR-based algorithm to ensure sensitive data remains protected by converting readable data into an unreadable format.

---

## 🚀 Key Features

* **XOR-Based Encryption**: Implements a bitwise XOR algorithm to demonstrate fundamental cryptographic principles.
* **Password Validation**: Includes a strength check system that analyzes character diversity (uppercase, lowercase, digits, and special characters).
* **Binary Safe**: Capable of processing various file types, including text files (.txt), images (.jpg), and documents (.pdf) without data corruption.
* **File Metadata**: A dedicated module to view file size in bytes and file type extensions.
* **Error Handling**: Robust checks for invalid file paths, weak passwords, and password mismatches during confirmation
---

## 🛠️ Technical Implementation

This project was developed for the **CSE 1210** course at Khulna University of Engineering & Technology:

* **Functions**: Employs user-defined functions with both "call by value" and "call by reference".
* **Data Structures**: Utilizes arrays and strings for managing file names and passwords.
* **File I/O**: Uses the `FILE` pointer with `rb` and `wb` modes to read and write binary data.
* **Efficiency**: Implements a 4096-byte buffer to process large data streams efficiently.
---

## 📋 Methodology

1. **Input**: User selects a mode (Encrypt, Decrypt, or File Info) from the menu.
2. **Validation**: The system prompts for a password and validates its complexity before proceeding.
3. **Processing**: The source file is XORed byte-by-byte with the password key.
4. **Output**: The results are saved to a new file, maintaining the original file's integrity.
---
## 🖥️ Sample Input & Output

### 1. File Encryption

**Input:**
* Choice: `1` 
* Input File: `sample.txt` 
* Output File: `encrypted.dat` 
* Password: `MyP@ss123` 

**Output:**
* `Encryption completed successfully! [cite_start]Output saved to: encrypted.dat` 

### 2. View File Information

**Input:**
* Choice: `3` 
* File Name: `sample.txt` 
**Output:**
* `File: sample.txt | Size: 245 bytes | [cite_start]Type: txt` 
---

## 💻 Requirements
* **Hardware**: At least 2 GB RAM and 500 MB free storage.
* **Software**: Windows/Linux OS with a C compiler like GCC or Code::Blocks.
---

## 🎓 Academic Credits

* **Student**: Debroop Ghosh Dostider
* **Roll**: 2309034
* **Department**: Electronics and Communication Engineering 
* **Institution**: Khulna University of Engineering & Technology (KUET) 
* **Date**: November 27, 2025 


