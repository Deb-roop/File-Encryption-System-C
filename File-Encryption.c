#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// XOR encrypt/decrypt function (binary-safe)
void xorEncryptDecrypt(unsigned char *data, size_t length, const char *key)
{
    size_t keyLength = strlen(key);
    for (size_t i = 0; i < length; i++)
    {
        data[i] ^= key[i % keyLength];
    }
}

// Check password strength
int checkPasswordStrength(const char *password)
{
    int length = strlen(password);
    int hasLower = 0, hasUpper = 0, hasDigit = 0, hasSpecial = 0;

    for (int i = 0; i < length; i++)
    {
        if (islower((unsigned char)password[i]))
            hasLower = 1;
        else if (isupper((unsigned char)password[i]))
            hasUpper = 1;
        else if (isdigit((unsigned char)password[i]))
            hasDigit = 1;
        else
            hasSpecial = 1;
    }

    int score = hasLower + hasUpper + hasDigit + hasSpecial;

    if (length < 6)
        return 0; // too short → weak
    if (score >= 3 && length >= 8)
        return 2; // strong
    if (score >= 2)
        return 1; // medium
    return 0;
}

// Function to get password with strength check and confirmation
void inputPass(char *key)
{
    char confirmKey[50];
    while (1)
    {
        printf("Enter the Password: ");
        scanf("%49s", key);

        int strength = checkPasswordStrength(key);
        if (strength == 0)
        {
            printf("Warning: Weak password! Try including uppercase, lowercase, digits, and special characters.\n");
            continue;
        }
        else if (strength == 1)
        {
            printf("Medium password. You can make it stronger by adding symbols or numbers.\n");
        }
        else
        {
            printf("Strong password!\n");
        }

        // Confirm password
        printf("Confirm the Password: ");
        scanf("%49s", confirmKey);

        if (strcmp(key, confirmKey) != 0)
        {
            printf("Error: Passwords do not match. Please try again.\n");
            continue;
        }

        // If matched, proceed
        printf("Password confirmed.\n");
        break;
    }
}

// Function to get file name
void inputFileName(const char *prompt, char *fileName)
{
    printf("%s", prompt);
    scanf("%99s", fileName);
}

// Show file info
void showFileInfo(const char *filename)
{
    FILE *file = fopen(filename, "rb");
    if (!file)
    {
        printf("Error: Could not open file '%s'\n", filename);
        return;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);

    printf("File: %s\n", filename);
    printf("Size: %ld bytes\n", size);
    printf("Type: %s\n", strchr(filename, '.') ? strchr(filename, '.') + 1 : "Unknown");
}

// Encrypt or decrypt file
void processFile(const char *inputFile, const char *outputFile, const char *key, int mode)
{
    FILE *input = fopen(inputFile, "rb");
    if (!input)
    {
        printf("Error: Could not open input file '%s'\n", inputFile);
        return;
    }

    FILE *output = fopen(outputFile, "wb");
    if (!output)
    {
        printf("Error: Could not open output file '%s'\n", outputFile);
        fclose(input);
        return;
    }

    unsigned char buffer[4096];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), input)) > 0)
    {
        xorEncryptDecrypt(buffer, bytesRead, key);
        fwrite(buffer, 1, bytesRead, output);
    }

    fclose(input);
    fclose(output);

    printf("\n%s completed successfully!\n", (mode == 1) ? "Encryption" : "Decryption");
    printf("Output saved to: %s\n", outputFile);
}

int main()
{
    char input_file[100];
    char output_file[100];
    char password[50];
    int choice;

    while (1)
    {
        printf("\n========= FILE ENCRYPTION TOOL =========\n");
        printf("1. Encrypt a File\n");
        printf("2. Decrypt a File\n");
        printf("3. View File Info\n");
        printf("4. Exit\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 4)
        {
            printf("Exiting program. Goodbye!\n");
            break;
        }

        if (choice == 3)
        {
            inputFileName("\nEnter the file name to check: ", input_file);
            showFileInfo(input_file);
            continue;
        }

        inputFileName("\nEnter input file name (with extension): ", input_file);
        inputFileName("Enter output file name (with extension): ", output_file);
        inputPass(password);

        if (choice == 1)
        {
            processFile(input_file, output_file, password, 1);
        }
        else if (choice == 2)
        {
            processFile(input_file, output_file, password, 2);
        }
        else
        {
            printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}
