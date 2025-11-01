#include <stdio.h>

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
void saleProcess(int isbns[], int quantities[], int bookCount);
void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);

int main() {
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int bookCount = 0; // Shuru mein koi kitab nahi
    int choice;

    do {
        printf("\n----- LIBERTY BOOKS INVENTORY MENU -----\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(isbns, titles, prices, quantities, &bookCount);
                break;

            case 2:
                saleProcess(isbns, quantities, bookCount);
                break;

            case 3:
                lowStockReport(isbns, titles, prices, quantities, bookCount);
                break;

            case 4:
                printf("Exiting the program... Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount) {
    if (*bookCount >= 100) // Agar inventory bhar chuka hai 
    { 
        printf("Cannot enter further more books. Inventory is full (100 books is max).\n");
        return;
    }
    int isbn;
    printf("Enter the ISBN to enter: ");
    scanf("%d", &isbn);

    int Duplicate = 0;
    for (int i = 0; i < *bookCount; i++) {  // Check existing book
        if (isbns[i] == isbn) {
            Duplicate = 1;
            break; 
        }
    }
    if (Duplicate) {
        printf("ISBN already exists. Book not added.\n");
        return;
    }

    // Add the new book if there is no duplicate
    isbns[*bookCount] = isbn;
    printf("Enter title: ");
    scanf(" %[^\n]", titles[*bookCount]);
    printf("Enter price: ");
    scanf("%f", &prices[*bookCount]);
    printf("Enter quantity: ");
    scanf("%d", &quantities[*bookCount]);

    (*bookCount)++;  // increase count
    printf("Book added successfully.\n");
}

void ProcessSale(int isbns[], int quantities[], int bookCount){
    int isbn;
    printf("Enter the isbn to check: \n");
    scanf("%d", &isbn);
    int SoldCopies = 0;
    printf("Enter the number of copies sold: ");
    scanf("%d", &SoldCopies);

    int Found = 0;
    for (int i = 0; i < bookCount; i++)
    {
        if (isbns[i] == isbn)
        {
            Found = 1; 
            if (quantities[i] >= SoldCopies) //stock kafi hai ya nahi 
            {
                quantities[i] = quantities[i] - SoldCopies;
            }
            else
            {
                printf("\nNot enough copies in stock.\n");
                printf("There are only %d books left.\n", quantities[i]);
            }
            break;
        }
    }
    if (!Found)
    {
        printf("Book not found.\n");
    }
}

void lowStockRep(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount)
{
    int found = 0;
    printf("\n\n LOW STOCK BOOKS REPORT \n");
    for (int i = 0; i < bookCount; i++)
    {
        if (quantities[i] < 5) // Agr stock aik khaas limit se kam hai
        {
            found = 1;
            printf("\n--- LOW STOCK BOOK ---\n");
            printf("ISBN: %d\n", isbns[i]);
            printf("Title: %s\n", titles[i]);
            printf("Price: %.2f\n", prices[i]);
            printf("Quantity left: %d\n", quantities[i]);
        }
    }

    if (!found)
    {
        printf("\nAll books have sufficient stock.\n");
    }
}