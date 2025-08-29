# SecureFileVault

**SecureFileVault** is a command-line file encryption and decryption tool built in **C++**.  
It includes a **login and signup system** with password hashing, ensuring that only authenticated users can encrypt/decrypt files.  
The project demonstrates **file handling, cryptography (XOR-based encryption), password security, and system-level programming**.

---

## Features
- **User Authentication**  
  - Secure **login & signup system** with hidden password input.  
  - Passwords stored as **hashed values** for security.  

- **File Encryption & Decryption**   
  - Uses XOR-based symmetric encryption with a secret key.  
  - Works on any file type (text, binary, images, etc.).  

- **Simple CLI Menu**   
  - Interactive menu for login/signup, encryption, and decryption.  
  - Error handling for invalid inputs and missing files.  

- **Cross-Platform**  
  - Works on Linux & macOS. (Can be adapted for Windows with small tweaks).  

---

## Tech Stack
- **Language**: C++ (C++11 and above)  
- **Concepts Used**:  
  - File I/O (read/write binary files)  
  - Basic Cryptography (XOR encryption)  
  - Hashing (std::hash for password security)  
  - OS-level features (hidden password input with `termios`)  

---

##  Project Structure
SecureFileVault/
│
├── src/
│ └── main.cpp # Main application code
│
├── users.txt # Stores registered users (auto-created on signup)
│
├── data/ # Example input/output files
│ └── test.txt
│
├── README.md # Documentation
└── .gitignore # Ignore build files & executables


---

##  How to Run

### 1. Clone Repository
```bash
git clone https://github.com/<your-username>/SecureFileVault.git
cd SecureFileVault

### 2. Compile
g++ src/main.cpp -o securevault

### 3. Run
./securevault

## Example Usage
====== Secure File Vault Login ======

1. Login
2. Sign Up
3. Exit
Choose an option: 2

Create new username: sakshi
Create password: *****
Account created successfully!

## Encrypt/Decrypt Menu
====== Secure File Vault Menu ======
1. Encrypt a file
2. Decrypt a file
3. Exit
Choose an option: 1

Enter input file path: data/test.txt
Enter output file path: data/test_encrypted.txt
Enter secret key: *****
Operation completed. Output written to: data/test_encrypted.txt

## Author
Sakshi Shakya
