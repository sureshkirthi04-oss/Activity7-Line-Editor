#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 500

char document[MAX_LINES][MAX_LENGTH];
int lineCount = 0;

void displayDocument()
{
    if (lineCount == 0)
    {
        printf("\nDocument is empty!\n");
        return;
    }

    printf("\n------ DOCUMENT ------\n");

    for (int i = 0; i < lineCount; i++)
    {
        printf("%d. %s\n", i + 1, document[i]);
    }

    printf("----------------------\n");
}

void insertLine()
{
    int position;
    char text[MAX_LENGTH];

    printf("Enter line number to insert: ");
    scanf("%d", &position);
    getchar();

    if (position < 1 || position > lineCount + 1)
    {
        printf("Invalid line number!\n");
        return;
    }

    if (lineCount >= MAX_LINES)
    {
        printf("Document is full!\n");
        return;
    }

    printf("Enter text: ");
    fgets(text, MAX_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';

    for (int i = lineCount; i >= position; i--)
    {
        strcpy(document[i], document[i - 1]);
    }

    strcpy(document[position - 1], text);
    lineCount++;

    printf("Line inserted successfully!\n");
}

void deleteLine()
{
    int position;

    printf("Enter line number to delete: ");
    scanf("%d", &position);

    if (position < 1 || position > lineCount)
    {
        printf("Invalid line number!\n");
        return;
    }

    for (int i = position - 1; i < lineCount - 1; i++)
    {
        strcpy(document[i], document[i + 1]);
    }

    lineCount--;

    printf("Line deleted successfully!\n");
}

void saveDocument()
{
    FILE *file = fopen("document.txt", "w");

    if (file == NULL)
    {
        printf("Unable to save file!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++)
    {
        fprintf(file, "%s\n", document[i]);
    }

    fclose(file);

    printf("Document saved successfully!\n");
}

void loadDocument()
{
    FILE *file = fopen("document.txt", "r");

    if (file == NULL)
    {
        printf("No saved document found.\n");
        return;
    }

    lineCount = 0;

    while (lineCount < MAX_LINES &&
           fgets(document[lineCount], MAX_LENGTH, file) != NULL)
    {
        document[lineCount][strcspn(document[lineCount], "\n")] = '\0';
        lineCount++;
    }

    fclose(file);

    printf("Document loaded successfully!\n");
}

int main()
{
    int choice;

    loadDocument();

    while (1)
    {
        printf("\n===== SIMPLE LINE EDITOR =====\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save Document\n");
        printf("5. Load Document\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insertLine();
                break;

            case 2:
                deleteLine();
                break;

            case 3:
                displayDocument();
                break;

            case 4:
                saveDocument();
                break;

            case 5:
                loadDocument();
                break;

            case 6:
                printf("Exiting Line Editor...\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}