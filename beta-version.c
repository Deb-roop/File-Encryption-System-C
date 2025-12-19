#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encrypt or decrypt the data
void xorEncryptDecrypt(char *data, int length, char *key)
{
    int keyLength = strlen(key);
    for (int i = 0; i < length / keyLength; i++)
        for (int j = 0; j < keyLength; j++)
            data[i * keyLength + j] = data[i * keyLength + j] ^ key[j];
}

// Function to take password from the user (Call by Reference)
void inputPass(char *key)
{
    printf("Enter the Password: ");
    scanf("%s", key);
}

// input file name
void inputFileName(char *fileName)
{
    printf("\nEnter the input file name (with extension): ");
    scanf("%s", fileName);
}

// output file name
void outputFileName(char *fileName)
{
    printf("\nEnter the output file name (with extension): ");
    scanf("%s", fileName);
}

int main()
{
    char input_file[50];  // String to hold file name
    char output_file[50]; // String to hold file name
    char password[50];    // String to hold password

    inputFileName(input_file);
    outputFileName(output_file);

    FILE *input = fopen(input_file, "r");   // Open the input file
    FILE *output = fopen(output_file, "w"); // Open the output file

    char options[2][20] = {"1.Encrypt", "2.Decrypt"};

    // printting the options
    printf("\nOptions: \n");
    for (int i = 0; i < 2; i++)
    {
        printf("%s\n", options[i]);
    }
    printf("\nEnter the option: ");
    int choice;
    scanf("%d", &choice);

    char input_data[1024]; // String to hold data from file
    fgets(input_data, sizeof(input_data), input);

    // Check if the file is empty
    if (input == NULL)
    {
        printf("Error opening input file");
        fclose(input);
        fclose(output);
        return 1;
    }

    inputPass(password); // Get password from user

    // Process the data
    xorEncryptDecrypt(input_data, strlen(input_data), password);

    // Write the data to the output file
    fputs(input_data, output);

    if (choice == 1)
    {
        printf("\n%s is encrypted to %s\n", input_file, output_file);
    }
    else
    {
        printf("\n%s is decrypted to %s\n", input_file, output_file);
    }

    fclose(input);  // Close the input file
    fclose(output); // Close the output file
    return 0;
}