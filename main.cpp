#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// ===== Clear Screen =====
void clearScreen() {
    system("cls"); // if not working, replace with system("clear");
}

// ===== Header =====
void header() {
    cout << "\n=============================================\n";
    cout << "         FILE ENCRYPTION SYSTEM              \n";
    cout << "=============================================\n";
}

// ===== Menu =====
void menu() {
    cout << "\n+-------------------------------------------+\n";
    cout << "|                MAIN MENU                  |\n";
    cout << "+-------------------------------------------+\n";
    cout << "| 1. Encrypt File                          |\n";
    cout << "| 2. Decrypt File                          |\n";
    cout << "| 3. File Info                             |\n";
    cout << "| 4. Preview File                          |\n";
    cout << "| 5. Copy File                             |\n";
    cout << "| 6. Delete File                           |\n";
    cout << "| 7. Exit                                  |\n";
    cout << "+-------------------------------------------+\n";
    cout << "Enter your choice: ";
}

// ===== Check File Exists =====
bool fileExists(string filename) {
    ifstream file(filename);
    return file.good();
}

// ===== Get File Size =====
long getFileSize(string filename) {
    ifstream file(filename, ios::binary | ios::ate);
    if (!file) return 0;
    return file.tellg();
}

// ===== Preview File =====
void previewFile(string filename) {
    ifstream file(filename);
    if (!file) {
        cout << "ERROR: Cannot open file!\n";
        return;
    }

    string line;
    int count = 0;

    cout << "\n----- FILE PREVIEW -----\n";
    while (getline(file, line) && count < 5) {
        cout << "> " << line << endl;
        count++;
    }
}

// ===== XOR Logic =====
char applyXOR(char ch, string key, int index) {
    return ch ^ key[index % key.length()];
}

// ===== Encrypt / Decrypt =====
void processFile(string input, string output, string key) {
    if (input == output) {
        cout << "ERROR: Input and Output file must be different!\n";
        return;
    }

    ifstream in(input, ios::binary);
    ofstream out(output, ios::binary);

    if (!in) {
        cout << "ERROR: Input file not found!\n";
        return;
    }

    if (!out) {
        cout << "ERROR: Cannot create output file!\n";
        return;
    }

    long total = getFileSize(input);
    long processed = 0;

    char ch;
    int i = 0;

    cout << "\nProcessing...\n";

    while (in.get(ch)) {
        char result = applyXOR(ch, key, i);
        out.put(result);

        i++;
        processed++;

        if (total > 0 && processed % 200 == 0) {
            int percent = (processed * 100) / total;
            cout << "\rProgress: " << percent << "%";
        }
    }

    cout << "\nSUCCESS: Operation completed!\n";

    in.close();
    out.close();
}

// ===== Copy File =====
void copyFile(string src, string dest) {
    ifstream in(src, ios::binary);
    ofstream out(dest, ios::binary);

    if (!in || !out) {
        cout << "ERROR: Copy failed!\n";
        return;
    }

    out << in.rdbuf();
    cout << "SUCCESS: File copied!\n";
}

// ===== Delete File =====
void deleteFile(string filename) {
    if (remove(filename.c_str()) == 0)
        cout << "SUCCESS: File deleted!\n";
    else
        cout << "ERROR: Delete failed!\n";
}

// ===== MAIN =====
int main() {
    int choice;
    string input, output, key;

    while (true) {
        clearScreen();
        header();
        menu();

        cin >> choice;

        switch (choice) {

        case 1:
            cout << "\nEnter input file: ";
            cin >> input;
            cout << "Enter output file: ";
            cin >> output;
            cout << "Enter key: ";
            cin >> key;

            processFile(input, output, key);
            system("pause");
            break;

        case 2:
            cout << "\nEnter encrypted file: ";
            cin >> input;
            cout << "Enter output file: ";
            cin >> output;
            cout << "Enter key: ";
            cin >> key;

            processFile(input, output, key);
            system("pause");
            break;

        case 3:
            cout << "\nEnter file name: ";
            cin >> input;

            if (fileExists(input)) {
                cout << "File exists\n";
                cout << "Size: " << getFileSize(input) << " bytes\n";
            } else {
                cout << "ERROR: File not found!\n";
            }
            system("pause");
            break;

        case 4:
            cout << "\nEnter file name: ";
            cin >> input;

            if (fileExists(input))
                previewFile(input);
            else
                cout << "ERROR: File not found!\n";

            system("pause");
            break;

        case 5:
            cout << "\nEnter source file: ";
            cin >> input;
            cout << "Enter destination file: ";
            cin >> output;

            copyFile(input, output);
            system("pause");
            break;

        case 6:
            cout << "\nEnter file name: ";
            cin >> input;

            deleteFile(input);
            system("pause");
            break;

        case 7:
            cout << "Exiting program...\n";
            return 0;

        default:
            cout << "Invalid choice!\n";
            system("pause");
        }
    }
}
