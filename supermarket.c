
#include <stdio.h>

struct Product
{
    int id;
    char name[30];
    float price;
};

struct BillItem
{
    struct Product product;
    int quantity;
    float amount;
};

struct Product products[] = {
    {1, "Rice", 60},
    {2, "Sugar", 45},
    {3, "Milk", 30},
    {4, "Bread", 40},
    {5, "Oil", 150},
    {6, "Soap", 35}
};

void displayProducts()
{
    int i;

    printf("\n--- PRODUCT LIST ---\n");
    printf("ID\tName\t\tPrice\n");

    for(i = 0; i < 6; i++)
    {
        printf("%d\t%-12s\t%.2f\n",
        products[i].id,
        products[i].name,
        products[i].price);
    }
}

void generateBill()
{
    struct BillItem items[50];
    int id, qty, i, count = 0;
    float total = 0;
    FILE *fp;

    while(count < 50)
    {
        printf("\nEnter Product ID (0 to finish): ");
        scanf("%d", &id);

        if(id == 0)
            break;

        for(i = 0; i < 6; i++)
        {
            if(products[i].id == id)
                break;
        }

        if(i == 6)
        {
            printf("Invalid Product ID!\n");
            continue;
        }

        printf("Enter Quantity: ");
        scanf("%d", &qty);

        if(qty <= 0)
        {
            printf("Invalid Quantity!\n");
            continue;
        }

        items[count].product = products[i];
        items[count].quantity = qty;
        items[count].amount = products[i].price * qty;

        total += items[count].amount;
        count++;
    }

    if(count == 0)
    {
        printf("\nNo products selected.\n");
        return;
    }

    fp = fopen("bills.txt", "a");

    if(fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    printf("\n========== SUPERMARKET BILL ==========\n");
    fprintf(fp, "\n========== SUPERMARKET BILL ==========\n");

    printf("Product\t\tQty\tPrice\tAmount\n");
    fprintf(fp, "Product\t\tQty\tPrice\tAmount\n");

    for(i = 0; i < count; i++)
    {
        printf("%-12s\t%d\t%.2f\t%.2f\n",
        items[i].product.name,
        items[i].quantity,
        items[i].product.price,
        items[i].amount);

        fprintf(fp, "%-12s\t%d\t%.2f\t%.2f\n",
        items[i].product.name,
        items[i].quantity,
        items[i].product.price,
        items[i].amount);
    }

    printf("--------------------------------------\n");
    printf("Total Amount: Rs. %.2f\n", total);

    fprintf(fp, "--------------------------------------\n");
    fprintf(fp, "Total Amount: Rs. %.2f\n", total);
    fprintf(fp, "======================================\n");

    fclose(fp);

    printf("\nBill saved successfully!\n");
}

void viewBills()
{
    FILE *fp;
    char ch;

    fp = fopen("bills.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo saved bills found!\n");
        return;
    }

    printf("\n--- SAVED BILLS ---\n");

    while((ch = fgetc(fp)) != EOF)
    {
        putchar(ch);
    }

    fclose(fp);
}

int main()
{
    int choice;

    do
    {
        printf("\n===== SUPERMARKET BILLING SYSTEM =====\n");
        printf("1. Display Products\n");
        printf("2. Generate Bill\n");
        printf("3. View Saved Bills\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                displayProducts();
                break;

            case 2:
                generateBill();
                break;

            case 3:
                viewBills();
                break;

            case 4:
                printf("\nThank you!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
