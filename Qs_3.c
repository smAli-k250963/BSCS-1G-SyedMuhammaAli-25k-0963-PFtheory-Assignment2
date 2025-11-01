#include <stdio.h>

void updateSector(int grid[][50], int row, int col);
void querySector(int grid[][50], int row, int col);
void systemDiagnostic(int grid[][50]);

int main() {
    int grid[50][50] = {0}; //store bitwise flags
    int choice = 0;

    while (choice != 4) {
        printf("\n===== IESCO Power Grid Monitoring System =====\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
        {
            int row, col;
            printf("\nEnter sector row (1-50): ");
            scanf("%d", &row);
            printf("Enter sector column (1-50): ");
            scanf("%d", &col);
            updateSector(grid, row - 1, col - 1);
            break;
        }

        case 2:
        {
            int row, col;
            printf("\nEnter sector row (1-50): ");
            scanf("%d", &row);
            printf("Enter sector column (1-50): ");
            scanf("%d", &col);
            querySector(grid, row - 1, col - 1);
            break;
        }

        case 3:
            systemDiagnostic(grid);
            break;

        case 4:
            printf("\nExiting program.\n");
            break;

        default:
            printf("\nInvalid choice! Try again.\n");
        }
    }
    return 0;
}
// update sector status using bitwise operations

void updateSector(int grid[][50], int row, int col) {
    
    int option, bitValue;
    int *sector = &grid[row][col]; // ptr to this sector’s integer

    printf("\n==== Update Sector (%d,%d) ====\n", row + 1, col + 1);
    printf("1.Power Status (bit 0)\n");
    printf("2.Overload Warning (bit 1)\n");
    printf("3.Maintenance Required (bit 2)\n");
    printf("Enter which status to update (1-3): ");
    scanf("%d", &option);

    printf("Enter new value (1 = On, 0 = Off): ");
    scanf("%d", &bitValue);

    int bitNumber = option - 1;

    if (bitValue == 1) {
        *sector = *sector | (1 << bitNumber); // initialize bit
    } else {
        *sector = *sector & ~(1 << bitNumber); // clear bit
    }

    printf("Sector (%d,%d) updated successfully.\n", row + 1, col + 1);
}

// human-readable sector status

void querySector(int grid[][50], int row, int col) {
    int sector = grid[row][col];

    printf("\n==== Sector Status (%d,%d) ====\n", row + 1, col + 1);

    // Check each bit
    if (sector & (1 << 0))
        printf("Power: On\n");
    else
        printf("Power: Off\n");

    if (sector & (1 << 1))
        printf("Overload: Yes\n");
    else
        printf("Overload: No\n");

    if (sector & (1 << 2))
        printf("Maintenance Required: Yes\n");
    else
        printf("Maintenance Required: No\n");

    printf("--------------------------------\n");
}
//run diagnostics

void systemDiagnostic(int grid[][50])
{
    int overloaded = 0;
    int maintenance = 0;

    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            int sector = grid[i][j];

            if (sector & (1 << 1)) //1 = Overload
                overloaded++;

            if (sector & (1 << 2)) //2 = Maint
                maintenance++;
        }
    }

    printf("\n==== System Diagnostic Report ====\n");
    printf("Total Overloaded Sectors: %d\n", overloaded);
    printf("Total Sectors Requiring Maintenance: %d\n", maintenance);
    printf("-----------------------------------\n");
}
