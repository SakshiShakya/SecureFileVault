#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <functional> // for std::hash
#include <termios.h>  // for hiding password input (macOS/Linux)
#include <unistd.h>

// ========== ENCRYPTION FUNCTION ==========
void xorEncryptDecrypt(std::vector<char>& data, const std::string& key) {
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] ^= key[i % key.length()];
    }
}

void encryptFile(const std::string& inputFile, const std::string& outputFile, const std::string& key) {
    std::ifstream file(inputFile, std::ios::binary);
    if (!file) {
        std::cerr << "❌ Error: Cannot open file " << inputFile << std::endl;
        return;
    }

    std::vector<char> buffer((std::istreambuf_iterator<char>(file)),
                              std::istreambuf_iterator<char>());
    file.close();

    xorEncryptDecrypt(buffer, key);

    std::ofstream out(outputFile, std::ios::binary);
    if (!out) {
        std::cerr << "❌ Error: Cannot write to file " << outputFile << std::endl;
        return;
    }

    out.write(buffer.data(), buffer.size());
    out.close();

    std::cout << "✅ Operation completed. Output written to: " << outputFile << "\n";
}

// ========== HIDE PASSWORD INPUT ==========
std::string getHiddenInput(const std::string& prompt) {
    std::string input;
    struct termios oldt, newt;

    std::cout << prompt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    std::getline(std::cin, input);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cout << std::endl;

    return input;
}

// ========== LOGIN SYSTEM ==========
std::string hashPassword(const std::string& password) {
    std::hash<std::string> hasher;
    size_t hashed = hasher(password);
    return std::to_string(hashed);
}

bool userExists(const std::string& username) {
    std::ifstream file("users.txt");
    std::string line;
    while (getline(file, line)) {
        std::istringstream iss(line);
        std::string storedUsername;
        iss >> storedUsername;
        if (storedUsername == username) return true;
    }
    return false;
}

bool signup() {
    std::string username, password;

    std::cout << "🆕 Create new username: ";
    std::getline(std::cin, username);

    if (userExists(username)) {
        std::cout << "❗ Username already exists. Try logging in.\n";
        return false;
    }

    password = getHiddenInput("🔑 Create password: ");
    std::string hashed = hashPassword(password);

    std::ofstream out("users.txt", std::ios::app);
    out << username << " " << hashed << "\n";
    out.close();

    std::cout << "✅ Account created successfully!\n";
    return true;
}

bool login() {
    std::string username, password;
    std::cout << "👤 Enter username: ";
    std::getline(std::cin, username);
    password = getHiddenInput("🔑 Enter password: ");

    std::ifstream file("users.txt");
    std::string line;
    std::string hashedInput = hashPassword(password);

    while (getline(file, line)) {
        std::istringstream iss(line);
        std::string storedUsername, storedHash;
        iss >> storedUsername >> storedHash;
        if (storedUsername == username && storedHash == hashedInput) {
            std::cout << "✅ Login successful!\n";
            return true;
        }
    }

    std::cout << "❌ Invalid credentials.\n";
    return false;
}

// ========== MAIN FUNCTION ==========
int main() {
    std::cout << "====== 🔐 Secure File Vault Login 🔐 ======\n";

    bool authenticated = false;
    while (!authenticated) {
        std::cout << "\n1. Login\n2. Sign Up\n3. Exit\nChoose an option: ";
        int authChoice;
        std::cin >> authChoice;
        std::cin.ignore(); // Clear newline

        if (authChoice == 1) {
            authenticated = login();
        } else if (authChoice == 2) {
            signup();
        } else if (authChoice == 3) {
            std::cout << "👋 Exiting. Goodbye!\n";
            return 0;
        } else {
            std::cout << "❗ Invalid option.\n";
        }
    }

    // After login
    int choice;
    std::string inputFile, outputFile, key;

    while (true) {
        std::cout << "\n====== 📁 Secure File Vault Menu ======\n";
        std::cout << "1. Encrypt a file\n";
        std::cout << "2. Decrypt a file\n";
        std::cout << "3. Exit\n";
        std::cout << "Choose an option: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1 || choice == 2) {
            std::cout << "Enter input file path: ";
            std::getline(std::cin, inputFile);
            std::cout << "Enter output file path: ";
            std::getline(std::cin, outputFile);
            key = getHiddenInput("Enter secret key: ");
            encryptFile(inputFile, outputFile, key);
        } else if (choice == 3) {
            std::cout << "👋 Exiting Secure File Vault. Goodbye!\n";
            break;
        } else {
            std::cout << "❗ Invalid option. Try again.\n";
        }
    }

    return 0;
}
