#include "header.h"

/* Print interactive menu options */
static void print_menu(void)
{
    printf("\n================ INVERTED SEARCH MENU ================\n");
    printf("1. Create Database\n");
    printf("2. Display Database\n");
    printf("3. Search Word\n");
    printf("4. Save Database\n");
    printf("5. Update Database (from Backup File)\n");
    printf("6. Exit\n");
    printf("======================================================\n");
    printf("Enter your choice: ");
}

int main(int argc, char *argv[])
{
    if (argc < 2) /* Ensure at least one input file is passed via command line */
    {
        printf("Usage: %s <file1.txt> [file2.txt ...]\n", argv[0]);
        return FAILURE;
    }

    m_list *hash_table[HASH_SIZE] = {NULL}; /* Initialize all 27 hash buckets to NULL */
    Slist *file_head = NULL;                /* Initialize validated file list head */

    for (int i = 1; i < argc; i++) /* Validate every command-line file argument */
    {
        validate_file(argv[i], &file_head);
    }

    if (file_head == NULL) /* Stop if none of the provided files are valid */
    {
        printf("ERROR: No valid .txt files available to index.\n");
        return FAILURE;
    }

    int choice;
    char cont = 'y';

    while (cont == 'y' || cont == 'Y') /* Main menu loop */
    {
        print_menu();

        if (scanf("%d", &choice) != 1) /* Handle non-numeric menu input cleanly */
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) /* Flush invalid characters in stdin */
            {
            }
            printf("ERROR: Please enter a valid number (1-6).\n");
            continue;
        }

        switch (choice) /* Dispatch user selection */
        {
            case 1:
                if (create_database(hash_table, file_head) == SUCCESS)
                {
                    printf("INFO: Database created successfully.\n");
                }
                else
                {
                    printf("ERROR: Failed to create database.\n");
                }
                break;

            case 2:
                display_database(hash_table);
                break;

            case 3:
            {
                char word[WORD_SIZE];
                printf("Enter word to search: ");
                if (scanf("%49s", word) == 1)
                {
                    search_database(hash_table, word);
                }
                break;
            }

            case 4:
                save_database(hash_table);
                break;

            case 5:
            {
                char backup_file[NAME_SIZE];
                printf("Enter backup file name to load: ");
                if (scanf("%49s", backup_file) == 1)
                {
                    update_database(hash_table, backup_file);
                }
                break;
            }

            case 6:
                printf("Exiting Inverted Search.\n");
                return SUCCESS;

            default:
                printf("ERROR: Invalid choice. Select between 1 and 6.\n");
                break;
        }

        printf("\nDo you want to continue? (y/n): ");
        scanf(" %c", &cont); /* Leading space skips leftover whitespace/newline */
    }

    return SUCCESS;
}
