#include <stdio.h>
#include <string.h>

// Customer info
char name[50];
char cnic[20];

// Inv arrays
int productCode[50];
float productPrice[50];
int productQuantity[50];
int productCount = 0; // how many products we have

// Cart arrays
int cartCode[50];
int cartQuantity[50];
int cartCount = 0;

//FUNC Decleration
void enterCustomerDetails();
void enterInventory();
void displayInventory();
void addItemToCart();
void displayTotalBill();
void showInvoice();

// MAIN
int main() {
    int choice;

    while (1) {
        printf("\n----- SUPERMARKET MENU -----\n");
        printf("1. Enter Customer Details\n");
        printf("2. Enter Inventory Data\n");
        printf("3. Display Inventory\n");
        printf("4. Add Item to Cart\n");
        printf("5. Display Total Bill\n");
        printf("6. Show Invoice\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: enterCustomerDetails(); break;
            case 2: enterInventory(); break;
            case 3: displayInventory(); break;
            case 4: addItemToCart(); break;
            case 5: displayTotalBill(); break;
            case 6: showInvoice(); break;
            case 7:
                printf("\nExiting the system... Goodbye!\n");
                return 0;
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
    return 0;
}

// FUNCTION DEF:

// customer name and CNIC
void CustDetails() {
    printf("\nEnter customer full name: ");
    getchar();  // clear newline from input buffer
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0'; // remove newline

    printf("Enter CNIC: ");
    fgets(cnic, sizeof(cnic), stdin);
    cnic[strcspn(cnic, "\n")] = '\0';

    printf("\nCustomer details recorded!\n");
}
// product data (code, price & quantity)
void enterInventory() {
    printf("\nHow many products do you want to enter? ");
    scanf("%d", &productCount);

    for (int i = 0; i < productCount; i++) {
        printf("\nEnter details for product %d:\n", i + 1);
        printf("Product code: ");
        scanf("%d", &productCode[i]);

        printf("Product price: ");
        scanf("%f", &productPrice[i]);

        printf("Product quantity: ");
        scanf("%d", &productQuantity[i]);
    }

    printf("\nInventory data recorded successfully!\n");
}
// Display inv data
void displayInventory() {
    printf("\n----- INVENTORY LIST -----\n");
    printf("Code\tPrice\tQuantity\n");
    for (int i = 0; i < productCount; i++) {
        printf("%d\t%.2f\t%d\n", productCode[i], productPrice[i], productQuantity[i]);
    }
}

//  Add item
void addItemToCart() {
    int code, qty, found = 0;

    printf("\nEnter product code to add: ");
    scanf("%d", &code);

    printf("Enter quantity: ");
    scanf("%d", &qty);

    for (int i = 0; i < productCount; i++) {
        if (productCode[i] == code) {
            found = 1;
            if (qty <= productQuantity[i]) {
                // add to cart
                cartCode[cartCount] = code;
                cartQuantity[cartCount] = qty;
                cartCount++;
                // update
                productQuantity[i] -= qty;
                printf("\nItem added to cart successfully!\n");
            } else {
                printf("\nNot enough stock available!\n");
            }
            break;
        }
    }
    if (!found) {
        printf("\nProduct code not found!\n");
    }
}
//  Display total and apply promo code if any
void displayTotalBill() {
    float total = 0;
    char promo[20];

    printf("\n----- BILL DETAILS -----\n");

    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < productCount; j++) {
            if (cartCode[i] == productCode[j]) {
                total += productPrice[j] * cartQuantity[i];
            }
        }
    }

    printf("Total bill (without discount): %.2f\n", total);

    printf("Do you have a promo code? (enter the code or type 'no'): ");
    scanf("%s", promo);

    if (strcmp(promo, "Eid2025") == 0) {
        total = total * 0.75; // 25% off
        printf("Promo applied! 25%% discount.\n");
    } else {
        printf("No valid promo code applied.\n");
    }
    printf("Final bill: %.2f\n", total);
}

//  Show invoice with customer and cart details
void showInvoice() {
    float total = 0;

    printf("\n---------- INVOICE ----------\n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    printf("\nCode\tQty\tPrice\tTotal\n");

    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < productCount; j++) {
            if (cartCode[i] == productCode[j]) {
                float itemTotal = productPrice[j] * cartQuantity[i];
                total += itemTotal;
                printf("%d\t%d\t%.2f\t%.2f\n",
                       productCode[j], cartQuantity[i], productPrice[j], itemTotal);
            }
        }
    }
    printf("---------------------------\n");
    printf("Total Bill(without discount if applicable): %.2f\n", total);
}
