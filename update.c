#include "header.h"

/* Load/merge saved records from a .txt backup file back into the hash table */
int update_database(m_list *hash[], char *backup_file)
{
    const char *ext = strrchr(backup_file, '.'); /* Verify .txt extension */
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("ERROR: Backup file must have a .txt extension\n");
        return FAILURE;
    }

    FILE *fp = fopen(backup_file, "r"); /* Open backup file for reading */
    if (fp == NULL)
    {
        printf("ERROR: Backup file '%s' does not exist\n", backup_file);
        return FAILURE;
    }

    char line[512];
    int loaded_records = 0;

    while (fgets(line, sizeof(line), fp) != NULL) /* Read one record line at a time */
    {
        size_t len = strlen(line);

        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) /* Trim line endings */
        {
            line[--len] = '\0';
        }

        if (len < 3 || line[0] != '#' || line[len - 1] != '#') /* Skip blank or malformed lines */
        {
            continue;
        }

        char *idx_str = strtok(line, "#;");    /* Token 1: hash index */
        char *word_str = strtok(NULL, "#;");   /* Token 2: word */
        char *fcount_str = strtok(NULL, "#;"); /* Token 3: file count */

        if (idx_str == NULL || word_str == NULL || fcount_str == NULL)
        {
            continue;
        }

        int index = atoi(idx_str);
        int file_count = atoi(fcount_str);

        if (index < 0 || index >= HASH_SIZE || file_count <= 0) /* Validate parsed bounds */
        {
            continue;
        }

        char word[WORD_SIZE];
        strncpy(word, word_str, WORD_SIZE - 1);
        word[WORD_SIZE - 1] = '\0';
        to_lower_case(word);

        /* Reuse existing main node if present, otherwise create a new main node */
        m_list *m_target = hash[index];
        while (m_target != NULL && strcmp(m_target->word, word) != 0)
        {
            m_target = m_target->m_link;
        }

        if (m_target == NULL)
        {
            m_target = malloc(sizeof(m_list));
            if (m_target == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(m_target->word, word);
            m_target->file_count = 0;
            m_target->s_link = NULL;
            m_target->m_link = hash[index];
            hash[index] = m_target;
        }

        int parsed_ok = 1;
        for (int i = 0; i < file_count; i++) /* Read each <filename>;<word_count> pair */
        {
            char *fname_str = strtok(NULL, "#;");
            char *wcount_str = strtok(NULL, "#;");

            if (fname_str == NULL || wcount_str == NULL)
            {
                parsed_ok = 0;
                break;
            }

            int wcount = atoi(wcount_str);
            if (wcount <= 0)
            {
                continue;
            }

            /* Check if sub-node for this file already exists */
            s_list *s_curr = m_target->s_link;
            s_list *s_match = NULL;
            while (s_curr != NULL)
            {
                if (strcmp(s_curr->filename, fname_str) == 0)
                {
                    s_match = s_curr;
                    break;
                }
                s_curr = s_curr->s_link;
            }

            if (s_match != NULL) /* Update count without duplicating file sub-node */
            {
                if (wcount > s_match->word_count)
                {
                    s_match->word_count = wcount;
                }
            }
            else /* Create new file sub-node */
            {
                s_list *s_new = malloc(sizeof(s_list));
                if (s_new == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }

                strncpy(s_new->filename, fname_str, NAME_SIZE - 1);
                s_new->filename[NAME_SIZE - 1] = '\0';
                s_new->word_count = wcount;
                s_new->s_link = m_target->s_link;
                m_target->s_link = s_new;
                m_target->file_count++;
            }
        }

        if (parsed_ok && m_target->file_count > 0)
        {
            loaded_records++;
        }
    }

    fclose(fp);
    printf("INFO: Updated database from %s (%d word entries processed)\n",
           backup_file, loaded_records);
    return SUCCESS;
}
