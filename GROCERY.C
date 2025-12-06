/*
------------------------------------------------------------
    GROCERY SHOP MANAGEMENT SYSTEM - v3.0
    Author   : Yogesh S
    Language : C
    Features : Add + Merge Stock, Display, Multi-Item Billing,
               Search, Delete, Update Price, Update Quantity,
               View Sales History
------------------------------------------------------------
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BILL_ITEMS 50

struct Item {
    char name[50];
    int quantity;
    float price;
};

struct BillItem {
    char name[50];
    int quantity;
    float price;
    float total;
};

void addItem();
void displayStock();
void generateBill();
void viewSalesHistory();
void searchItem();
void deleteItem();
void updatePrice();
void updateQuantity();

FILE *stockFile, *salesFile;

int main() {
    int choice;

    while (1) {
        printf("\n===== Grocery Shop Management System =====\n");
        printf("1. Add Item to Stock\n");
        printf("2. Display Stock\n");
        printf("3. Generate Bill\n");
	printf("4. View Sales History\n");
	printf("5. Search Item\n");
	printf("6. Delete Item\n");
	printf("7. Update Item Price\n");
	printf("8. Update Item Quantity\n");
	printf("9. Exit\n");
	printf("------------------------------------------\n");
	printf("Enter your choice: ");

	if (scanf("%d", &choice) != 1) {
	    printf("Invalid input! Please enter a number.\n");
	    while (getchar() != '\n');
	    continue;
	}

	switch (choice) {
	    case 1: addItem(); break;
	    case 2: displayStock(); break;
	    case 3: generateBill(); break;
	    case 4: viewSalesHistory(); break;
	    case 5: searchItem(); break;
	    case 6: deleteItem(); break;
	    case 7: updatePrice(); break;
	    case 8: updateQuantity(); break;
	    case 9: printf("Exiting... Thank you!\n"); exit(0);
	    default: printf("Invalid choice! Try again.\n");
	}
    }
}

/* Add new item or merge with existing item */
void addItem() {
    struct Item newItem, existing;
    int found = 0;
    FILE *tempFile;

    printf("Enter item name: ");
    scanf("%s", newItem.name);
    printf("Enter quantity: ");
    scanf("%d", &newItem.quantity);
    printf("Enter price: ");
    scanf("%f", &newItem.price);

    stockFile = fopen("stock.txt", "r");

    if (stockFile == NULL) {
	stockFile = fopen("stock.txt", "w");
        fprintf(stockFile, "%s %d %.2f\n", newItem.name, newItem.quantity, newItem.price);
        fclose(stockFile);
        printf("Item added successfully.\n");
        return;
    }

    tempFile = fopen("temp.txt", "w");

    while (fscanf(stockFile, "%s %d %f", existing.name, &existing.quantity, &existing.price) != EOF) {
        if (strcmp(existing.name, newItem.name) == 0) {
            existing.quantity += newItem.quantity;
            existing.price = newItem.price; 
	    found = 1;
        }
        fprintf(tempFile, "%s %d %.2f\n", existing.name, existing.quantity, existing.price);
    }

    if (!found) {
        fprintf(tempFile, "%s %d %.2f\n", newItem.name, newItem.quantity, newItem.price);
    }

    fclose(stockFile);
    fclose(tempFile);
    remove("stock.txt");
    rename("temp.txt", "stock.txt");

    if (found)
        printf("Item existed. Quantity updated successfully.\n");
    else
        printf("Item added successfully.\n");
}

/* Display stock */
void displayStock() {
    struct Item item;
    stockFile = fopen("stock.txt", "r");

    if (stockFile == NULL) {
	printf("No stock available.\n");
        return;
    }

    printf("\n%-20s %-10s %-10s\n", "Item Name", "Quantity", "Price");
    printf("---------------------------------------------\n");

    while (fscanf(stockFile, "%s %d %f", item.name, &item.quantity, &item.price) != EOF) {
        printf("%-20s %-10d %-10.2f\n", item.name, item.quantity, item.price);
	if (item.quantity < 5)
            printf("  Low stock warning for %s!\n", item.name);
    }

    fclose(stockFile);
}

/* Generate bill for multiple items */
void generateBill() {
    struct Item stockItem;
    struct BillItem billItems[MAX_BILL_ITEMS];
    int billCount = 0;
    float grandTotal = 0.0f;
    float priceUsed=0.0f,lineTotal=0.0f;
    int i, found=0,enough=0;
    char itemName[50];
    int qty;
    FILE *tempFile;
    while (1) {
	printf("\nEnter item name (0 to stop): ");
	scanf("%s", itemName);

	if (strcmp(itemName, "0") == 0)
	    break;

	printf("Enter quantity: ");
	scanf("%d", &qty);

	stockFile = fopen("stock.txt", "r");
	tempFile = fopen("temp.txt", "w");
	salesFile = fopen("sales.txt", "a");

	while (fscanf(stockFile, "%s %d %f", stockItem.name, &stockItem.quantity, &stockItem.price) != EOF) {
	    if (strcmp(stockItem.name, itemName) == 0) {
		found = 1;
		if (qty <= stockItem.quantity) {
		    enough = 1;
		    priceUsed = stockItem.price;
		    lineTotal = qty * stockItem.price;
		    stockItem.quantity -= qty;
		    fprintf(salesFile, "%s %d %.2f\n", stockItem.name, qty, lineTotal);
		} else {
		    printf("Not enough stock! Available: %d\n", stockItem.quantity);
		}
	    }
	    fprintf(tempFile, "%s %d %.2f\n", stockItem.name, stockItem.quantity, stockItem.price);
	}

	fclose(stockFile);
	fclose(tempFile);
	fclose(salesFile);

	remove("stock.txt");
	rename("temp.txt", "stock.txt");

	if (!found)
	    printf("Item not found.\n");
	else if (found && enough) {
	    strcpy(billItems[billCount].name, itemName);
	    billItems[billCount].quantity = qty;
	    billItems[billCount].price = priceUsed;
	    billItems[billCount].total = lineTotal;
	    grandTotal += lineTotal;
	    billCount++;
	}
    }

    if (billCount == 0) {
	printf("No items added to bill.\n");
	return;
    }

    printf("\n=========== BILL ===========\n");
    printf("%-15s %-8s %-10s %-10s\n","Item","Qty","Price","Total");
    printf("-----------------------------------------\n");

    for (i = 0; i < billCount; i++) {
        printf("%-15s %-8d %-10.2f %-10.2f\n",
            billItems[i].name,
            billItems[i].quantity,
            billItems[i].price,
            billItems[i].total);
    }

    printf("-----------------------------------------\n");
    printf("Grand Total: %.2f\n", grandTotal);
    printf("===============================\n");
}

/* Sales history */
void viewSalesHistory() {
    struct Item item;
    salesFile = fopen("sales.txt", "r");

    if (salesFile == NULL) {
        printf("No sales history.\n");
        return;
    }

    printf("\n%-20s %-10s %-10s\n", "Item Name", "Qty", "Total");
    printf("---------------------------------------------\n");

    while (fscanf(salesFile, "%s %d %f", item.name, &item.quantity, &item.price) != EOF) {
        printf("%-20s %-10d %-10.2f\n",
            item.name, item.quantity, item.price);
    }

    fclose(salesFile);
}

/* Search item */
void searchItem() {
    struct Item item;
    char search[50];
    int found = 0;

    stockFile = fopen("stock.txt", "r");

    printf("Enter item name to search: ");
    scanf("%s", search);

    while (fscanf(stockFile, "%s %d %f", item.name, &item.quantity, &item.price) != EOF) {
        if (strcmp(item.name, search) == 0) {
            printf("Item: %s | Quantity: %d | Price: %.2f\n",
                item.name, item.quantity, item.price);
            found = 1;
            break;
        }
    }

    if (!found) printf("Item not found.\n");
    fclose(stockFile);
}

/* Delete item */
void deleteItem() {
    struct Item item;
    char delName[50];
    int found = 0;

    FILE *tempFile = fopen("temp.txt", "w");
    stockFile = fopen("stock.txt", "r");

    printf("Enter item name to delete: ");
    scanf("%s", delName);

    while (fscanf(stockFile, "%s %d %f", item.name, &item.quantity, &item.price) != EOF) {
        if (strcmp(item.name, delName) != 0)
            fprintf(tempFile, "%s %d %.2f\n", item.name, item.quantity, item.price);
        else
            found = 1;
    }

    fclose(stockFile);
    fclose(tempFile);
    remove("stock.txt");
    rename("temp.txt", "stock.txt");

    if (found) printf("Deleted successfully.\n");
    else printf("Item not found.\n");
}

/* Update price */
void updatePrice() {
    struct Item item;
    char name[50];
    float newPrice;
    int found = 0;

    FILE *tempFile = fopen("temp.txt", "w");
    stockFile = fopen("stock.txt", "r");

    printf("Enter item name to update price: ");
    scanf("%s", name);
    printf("Enter new price: ");
    scanf("%f", &newPrice);

    while (fscanf(stockFile, "%s %d %f", item.name, &item.quantity, &item.price) != EOF) {
        if (strcmp(item.name, name) == 0) {
            item.price = newPrice;
	    found = 1;
        }
        fprintf(tempFile, "%s %d %.2f\n", item.name, item.quantity, item.price);
    }

    fclose(stockFile);
    fclose(tempFile);
    remove("stock.txt");
    rename("temp.txt", "stock.txt");

    if (found) printf("Price Updated Successfully.\n");
    else printf("Item not found.\n");
}

/* Update quantity */
void updateQuantity() {
    struct Item item;
    char name[50];
    int newQty;
    int found = 0;

    FILE *tempFile = fopen("temp.txt", "w");
    stockFile = fopen("stock.txt", "r");

    printf("Enter item name to update quantity: ");
    scanf("%s", name);
    printf("Enter new quantity: ");
    scanf("%d", &newQty);

    while (fscanf(stockFile, "%s %d %f", item.name, &item.quantity, &item.price) != EOF) {
        if (strcmp(item.name, name) == 0) {
            item.quantity = newQty;
            found = 1;
        }
        fprintf(tempFile, "%s %d %.2f\n", item.name, item.quantity, item.price);
    }

    fclose(stockFile);
    fclose(tempFile);
    remove("stock.txt");
    rename("temp.txt", "stock.txt");

    if (found) printf("Quantity updated successfully.\n");
    else printf("Item not found.\n");
}
