#include "header.h"

/* Export hash table contents to a .txt backup file in structured format */
int save_database(m_list *hash_t[])
{
    char filename[NAME_SIZE];

    printf("Enter backup file name (e.g., backup.txt): ");
    if (scanf("%49s", filename) != 1) /* Read backup file name safely */
    {
        printf("ERROR: Invalid input\n");
        return FAILURE;
    }

    const char *ext = strrchr(filename, '.'); /* Check final extension */
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("ERROR: File must have a .txt extension\n");
        return FAILURE;
    }

    FILE *fp = fopen(filename, "w"); /* Open backup file in write mode (overwrites old content) */
    if (fp == NULL)
    {
        printf("ERROR: Unable to open %s for writing\n", filename);
        return FAILURE;
    }

    /* Record format: #<index>;<word>;<file_count>;<file1>;<count1>;...;# */
    for (int i = 0; i < HASH_SIZE; i++)
    {
        m_list *m_temp = hash_t[i];
        while (m_temp != NULL)
        {
            fprintf(fp, "#%d;%s;%d;", i, m_temp->word, m_temp->file_count); /* Write header fields */

            s_list *s_temp = m_temp->s_link;
            while (s_temp != NULL) /* Write all (filename, count) pairs */
            {
                fprintf(fp, "%s;%d;", s_temp->filename, s_temp->word_count);
                s_temp = s_temp->s_link;
            }

            fprintf(fp, "#\n"); /* Closing delimiter and newline per word entry */
            m_temp = m_temp->m_link;
        }
    }

    fclose(fp); /* Flush and close backup file */
    printf("INFO: Database saved successfully to %s\n", filename);
    return SUCCESS;
}
