#include <stdio.h>

#define FILE_NAME "/tmp/medicines.txt"

// Structure to store medicine details
struct Medicine
{
    int id, quantity, month, year;
    char name[30];
    float price;
};

struct Medicine m[100];
int n = 0;

// Function to create sample medicine file
void createSampleFile()
{
    FILE *fp;

    fp = fopen(FILE_NAME, "w");

    if(fp == NULL)
    {
        printf("\nFile Creation Failed!");
        return;
    }

    fprintf(fp, "101 Paracetamol 50 2.50 12 2027\n");
    fprintf(fp, "102 Crocin 25 3.00 5 2027\n");
    fprintf(fp, "103 Dolo650 40 4.50 8 2028\n");
    fprintf(fp, "104 Azithromycin 15 12.00 3 2027\n");
    fprintf(fp, "105 Cetirizine 8 5.00 11 2027\n");
    fprintf(fp, "106 Amoxicillin 30 8.50 6 2028\n");
    fprintf(fp, "107 Ibuprofen 5 6.00 9 2027\n");
    fprintf(fp, "108 VitaminC 60 2.00 4 2028\n");
    fprintf(fp, "109 Omeprazole 20 7.50 10 2027\n");
    fprintf(fp, "110 Metformin 35 4.00 7 2028\n");
    fprintf(fp, "111 Aspirin 12 3.50 2 2027\n");
    fprintf(fp, "112 Antacid 45 5.50 12 2028\n");

    fclose(fp);
}

// Function to load medicine records
void loadMedicines()
{
    FILE *fp;

    fp = fopen(FILE_NAME, "r");

    if(fp == NULL)
    {
        createSampleFile();

        fp = fopen(FILE_NAME, "r");

        if(fp == NULL)
        {
            printf("\nUnable to open file!");
            return;
        }
    }

    n = 0;

    while(n < 100 &&
          fscanf(fp, "%d %29s %d %f %d %d",
          &m[n].id,
          m[n].name,
          &m[n].quantity,
          &m[n].price,
          &m[n].month,
          &m[n].year) == 6)
    {
        n++;
    }

    fclose(fp);

    printf("\n%d Medicine Records Loaded Successfully!", n);
}

// Function to save medicine records
void saveMedicines()
{
    FILE *fp;
    int i;

    fp = fopen(FILE_NAME, "w");

    if(fp == NULL)
    {
        printf("\nUnable to save file!");
        return;
    }

    for(i = 0; i < n; i++)
    {
        fprintf(fp, "%d %s %d %.2f %d %d\n",
                m[i].id,
                m[i].name,
                m[i].quantity,
                m[i].price,
                m[i].month,
                m[i].year);
    }

    fclose(fp);
}

// Function to add a new medicine
void addMedicine()
{
    if(n >= 100)
    {
        printf("\nStorage Full!");
        return;
    }

    printf("\nEnter Medicine ID: ");
    scanf("%d", &m[n].id);

    printf("Enter Medicine Name: ");
    scanf("%29s", m[n].name);

    printf("Enter Quantity: ");
    scanf("%d", &m[n].quantity);

    printf("Enter Price: ");
    scanf("%f", &m[n].price);

    printf("Enter Expiry Month and Year: ");
    scanf("%d%d", &m[n].month, &m[n].year);

    n++;

    saveMedicines();

    printf("\nMedicine Added Successfully!");
}

// Function to display all medicines
void displayMedicines()
{
    int i;

    for(i = 0; i < n; i++)
    {
        printf("\nID: %d", m[i].id);
        printf("\nName: %s", m[i].name);
        printf("\nQuantity: %d", m[i].quantity);
        printf("\nPrice: %.2f", m[i].price);
        printf("\nExpiry: %d/%d\n",
               m[i].month, m[i].year);
    }
}

// Function to search for a medicine
void searchMedicine()
{
    int id, i;

    printf("\nEnter Medicine ID: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(m[i].id == id)
        {
            printf("\nMedicine Found!");
            printf("\nName: %s", m[i].name);
            printf("\nQuantity: %d\n", m[i].quantity);
            return;
        }
    }

    printf("\nMedicine Not Found!\n");
}

// Function to update medicine quantity
void updateStock()
{
    int id, i;

    printf("\nEnter Medicine ID: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(m[i].id == id)
        {
            printf("Enter New Quantity: ");
            scanf("%d", &m[i].quantity);

            saveMedicines();

            printf("\nStock Updated!\n");
            return;
        }
    }

    printf("\nMedicine Not Found!\n");
}

// Function to check expired medicines
void checkExpiry()
{
    int i, month, year;

    printf("\nEnter Current Month and Year: ");
    scanf("%d%d", &month, &year);

    for(i = 0; i < n; i++)
    {
        if(m[i].year < year ||
          (m[i].year == year && m[i].month < month))
        {
            printf("\nExpired: %s", m[i].name);
        }
    }
}

// Function to display low stock medicines
void lowStock()
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(m[i].quantity < 10)
        {
            printf("\n%s - Quantity: %d",
                   m[i].name, m[i].quantity);
        }
    }
}

// Function to calculate inventory value
void inventoryValue()
{
    int i;
    float total = 0;

    for(i = 0; i < n; i++)
    {
        total += m[i].quantity * m[i].price;
    }

    printf("\nTotal Inventory Value = %.2f\n", total);
}

// Function to delete a medicine record
void deleteMedicine()
{
    int id, i, j;

    printf("\nEnter Medicine ID: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(m[i].id == id)
        {
            for(j = i; j < n - 1; j++)
            {
                m[j] = m[j + 1];
            }

            n--;

            saveMedicines();

            printf("\nMedicine Deleted!\n");
            return;
        }
    }

    printf("\nMedicine Not Found!\n");
}

// Main function
int main()
{
    int choice;

    // Load medicine records from file
    loadMedicines();

    do
    {
        printf("\n\n--- MEDICINE STOCK MANAGEMENT ---");
        printf("\n1. Add Medicine");
        printf("\n2. Display Medicines");
        printf("\n3. Search Medicine");
        printf("\n4. Update Stock");
        printf("\n5. Check Expired Medicines");
        printf("\n6. Display Low Stock");
        printf("\n7. Calculate Inventory Value");
        printf("\n8. Delete Medicine");
        printf("\n9. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addMedicine(); break;
            case 2: displayMedicines(); break;
            case 3: searchMedicine(); break;
            case 4: updateStock(); break;
            case 5: checkExpiry(); break;
            case 6: lowStock(); break;
            case 7: inventoryValue(); break;
            case 8: deleteMedicine(); break;
            case 9: printf("\nThank You!"); break;
            default: printf("\nInvalid Choice!");
        }

    } while(choice != 9);

    return 0;
}