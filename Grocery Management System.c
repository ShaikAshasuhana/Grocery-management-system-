#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Grocery {
    int id;
    char name[50];
    float price;
    int quantity;
};

// Function prototypes
void addItem();
void displayItems();
void searchItem();
void deleteItem();
void updateItem();
void sortItems();
void totalInventoryValue();
void clearAllData();

// Main menu
int main() {
    int choice;
    while (1) {
        printf("\n==== Grocery Management System ====\n");
        printf("1. Add Item\n");
        printf("2. Display Items\n");
        printf("3. Search Item\n");
        printf("4. Delete Item\n");
        printf("5. Update Item\n");
        printf("6. Sort Items\n");
        printf("7. Total Inventory Value\n");
        printf("8. Clear All Data\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: addItem(); break;
        case 2: displayItems(); break;
        case 3: searchItem(); break;
        case 4: deleteItem(); break;
        case 5: updateItem(); break;
        case 6: sortItems(); break;
        case 7: totalInventoryValue(); break;
        case 8: clearAllData(); break;
        case 9:
            printf("Exiting... Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Function to add a grocery item
void addItem() {
    FILE *fp;
    struct Grocery g;
    fp = fopen("grocery.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter item ID: ");
    scanf("%d", &g.id);
    printf("Enter item name: ");
    getchar();
    fgets(g.name, 50, stdin);
    g.name[strcspn(g.name, "\n")] = 0;
    printf("Enter price: ");
    scanf("%f", &g.price);
    printf("Enter quantity: ");
    scanf("%d", &g.quantity);

    fwrite(&g, sizeof(g), 1, fp);
    fclose(fp);
    printf("Item added successfully!\n");
}

// Function to display all items
void displayItems() {
    FILE *fp;
    struct Grocery g;
    fp = fopen("grocery.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s\n", "ID", "Name", "Price", "Quantity");
    printf("-----------------------------------------------------\n");
    while (fread(&g, sizeof(g), 1, fp)) {
        printf("%-10d %-20s %-10.2f %-10d\n", g.id, g.name, g.price, g.quantity);
    }
    fclose(fp);
}

// Function to search for an item
void searchItem() {
    FILE *fp;
    struct Grocery g;
    int id, found = 0;

    fp = fopen("grocery.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter item ID to search: ");
    scanf("%d", &id);

    while (fread(&g, sizeof(g), 1, fp)) {
        if (g.id == id) {
            printf("\nItem Found:\n");
            printf("ID: %d\nName: %s\nPrice: %.2f\nQuantity: %d\n",
                   g.id, g.name, g.price, g.quantity);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Item not found!\n");

    fclose(fp);
}

// Function to delete an item
void deleteItem() {
    FILE *fp, *temp;
    struct Grocery g;
    int id, found = 0;

    fp = fopen("grocery.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    temp = fopen("temp.txt", "w");

    printf("Enter item ID to delete: ");
    scanf("%d", &id);

    while (fread(&g, sizeof(g), 1, fp)) {
        if (g.id == id)
            found = 1;
        else
            fwrite(&g, sizeof(g), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("grocery.txt");
    rename("temp.txt", "grocery.txt");

    if (found)
        printf("Item deleted successfully!\n");
    else
        printf("Item not found!\n");
}

// Function to update an item
void updateItem() {
    FILE *fp;
    struct Grocery g;
    int id, found = 0;
    fp = fopen("grocery.txt", "r+");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter item ID to update: ");
    scanf("%d", &id);

    while (fread(&g, sizeof(g), 1, fp)) {
        if (g.id == id) {
            printf("Enter new name: ");
            getchar();
            fgets(g.name, 50, stdin);
            g.name[strcspn(g.name, "\n")] = 0;
            printf("Enter new price: ");
            scanf("%f", &g.price);
            printf("Enter new quantity: ");
            scanf("%d", &g.quantity);

            fseek(fp, -sizeof(g), SEEK_CUR);
            fwrite(&g, sizeof(g), 1, fp);
            found = 1;
            printf("Item updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf(" Item not found!\n");

    fclose(fp);
}

// Function to sort items (by price or name)
void sortItems() {
    FILE *fp;
    struct Grocery g[100];
    int count = 0, i, j, choice;

    fp = fopen("grocery.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&g[count], sizeof(struct Grocery), 1, fp))
        count++;
    fclose(fp);

    if (count == 0) {
        printf("No items to sort!\n");
        return;
    }

    printf("Sort by:\n1. Name\n2. Price\nEnter choice: ");
    scanf("%d", &choice);

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            int swap = 0;
            if (choice == 1 && strcmp(g[i].name, g[j].name) > 0)
                swap = 1;
            else if (choice == 2 && g[i].price > g[j].price)
                swap = 1;

            if (swap) {
                struct Grocery temp = g[i];
                g[i] = g[j];
                g[j] = temp;
            }
        }
    }

    printf("\nSorted Items:\n");
    printf("%-10s %-20s %-10s %-10s\n", "ID", "Name", "Price", "Quantity");
    printf("-----------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-10d %-20s %-10.2f %-10d\n", g[i].id, g[i].name, g[i].price, g[i].quantity);
    }
}

// Function to calculate total inventory value
void totalInventoryValue() {
    FILE *fp;
    struct Grocery g;
    float total = 0;

    fp = fopen("grocery.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&g, sizeof(g), 1, fp)) {
        total += g.price * g.quantity;
    }
    fclose(fp);
    printf("\n Total Inventory Value: ₹%.2f\n", total);
}

// Function to clear all data
void clearAllData() {
    int confirm;
    printf("Are you sure you want to delete all records? (1 = Yes, 0 = No): ");
    scanf("%d", &confirm);

    if (confirm == 1) {
        remove("grocery.txt");
        printf(" All data cleared successfully!\n");
    } else {
        printf("Action cancelled.\n");
    }
}

