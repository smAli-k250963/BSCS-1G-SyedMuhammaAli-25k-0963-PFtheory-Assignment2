#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Define constants for the bit masks
// (1 << 1) is 00000010 (toggles 2nd bit)
// (1 << 4) is 00010000 (toggles 5th bit)
#define MASK_BIT_2 (1 << 1)
#define MASK_BIT_5 (1 << 4)
#define BUFFER_SIZE 256

//Func Prototypes
void encryptText(char plainText[]);
void decryptText(char encodedText[]);

int main() {
    int userSelection;
    char textBuffer[BUFFER_SIZE];
    bool appRunning = true;       // Use a boolean flag for the main loop
    do {
        printf("\n==== TCS Comm-Link Utility ====\n");
        printf("1. Encrypt a Message\n");
        printf("2. Decrypt a Message\n");
        printf("3. Exit Program\n");
        printf("Please enter your choice (1-3): ");
        
        scanf("%d", &userSelection);
        getchar(); //Clear newline char
        switch (userSelection) {
            case 1:
                printf("\nEnter message to ENCRYPT: ");
                fgets(textBuffer, sizeof(textBuffer), stdin);
                // Remove newline char added by fgets
                textBuffer[strcspn(textBuffer, "\n")] = '\0'; 
                
                encryptText(textBuffer);
                break;

            case 2:
                printf("\nEnter message to DECRYPT: ");
                fgets(textBuffer, sizeof(textBuffer), stdin);       
                // Remove newline char
                textBuffer[strcspn(textBuffer, "\n")] = '\0';
                
                decryptText(textBuffer);
                break;
            case 3:
                printf("\nShutting down utility. Goodbye!\n");
                appRunning = false; //exit loop
                break;

            default:
                printf("\nInvalid selection. Please choose 1, 2, or 3.\n");
        }
    } while (appRunning); // Loop continues as long as appRunning is true
    return 0;
}
/* Encodes a message using the specified algorithm:
 1. Reverses the string.
 2. Toggles the 2nd and 5th bits of each character. */
void encryptText(char plainText[]) {
    int len = strlen(plainText);
    char encrypted[BUFFER_SIZE];
    //Reverse and toggle bits in a single pass
    for (int i = 0; i < len; i++) {
        char originalChar = plainText[len - i - 1];
        encrypted[i] = originalChar ^ MASK_BIT_2 ^ MASK_BIT_5;
    }
    encrypted[len] = '\0'; //null terminator
    printf("\nEncrypted Message: %s\n", encrypted);
}
/*
 Decodes a message by reversing the encoding algorithm:
 1 Toggles the 2nd and 5th bits of each character
 2 Reverses the resulting string
 */
void decryptText(char encodedText[]) {
    int len = strlen(encodedText);
    // Use more descriptive variable names
    char toggledText[BUFFER_SIZE];
    char decryptedText[BUFFER_SIZE];

    //Undo the bit toggling
    //toggle the bits before reversing
    for (int i = 0; i < len; i++) {
        toggledText[i] = encodedText[i] ^ MASK_BIT_2 ^ MASK_BIT_5;
    }
    toggledText[len] = '\0'; //null terminator
    // Undo the reversal
    for (int i = 0; i < len; i++) {
        decryptedText[i] = toggledText[len - i - 1];
    }
    decryptedText[len] = '\0'; //null terminator
    printf("\nDecrypted Message: %s\n", decryptedText);
}