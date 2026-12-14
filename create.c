#include "header.h"

/* Build inverted index hash table from all validated files */
int create_database(m_list *hash[], Slist *file_head)
{
    Slist *f_temp = file_head; /* Start from first validated file */

    while (f_temp != NULL)
    {
        if (is_file_present_db(hash, f_temp->filename)) /* Skip if already indexed */
        {
            printf("INFO: %s skipped (already in database)\n", f_temp->filename);
            f_temp = f_temp->link;
            continue;
        }

        FILE *fp = fopen(f_temp->filename, "r"); /* Open current file for reading words */
        if (fp == NULL)
        {
            printf("ERROR: Unable to open file %s\n", f_temp->filename);
            f_temp = f_temp->link;
            continue;
        }

        char temp_word[WORD_SIZE];

        while (fscanf(fp, "%49s", temp_word) == 1) /* Read one whitespace-delimited word at a time */
        {
            to_lower_case(temp_word);              /* Normalize case so "Hello" and "hello" match */
            int index = get_hash_index(temp_word); /* Compute bucket index (0..26) */

            if (hash[index] == NULL) /* Bucket is empty; create first main + sub node */
            {
                if (create_main_node(&hash[index], temp_word, f_temp->filename) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
            else
            {
                int word_found = 0;
                m_list *m_temp = hash[index];

                while (m_temp != NULL) /* Search main nodes in this bucket */
                {
                    if (strcmp(m_temp->word, temp_word) == 0) /* Word already exists in main list */
                    {
                        word_found = 1;
                        int file_found = 0;
                        s_list *s_temp = m_temp->s_link;

                        while (s_temp != NULL) /* Check sub-list for current file */
                        {
                            if (strcmp(s_temp->filename, f_temp->filename) == 0)
                            {
                                s_temp->word_count++; /* Increment word count in same file */
                                file_found = 1;
                                break;
                            }
                            s_temp = s_temp->s_link;
                        }

                        if (!file_found) /* Word seen before, but in a new file */
                        {
                            s_list *s_new = malloc(sizeof(s_list));
                            if (s_new == NULL)
                            {
                                fclose(fp);
                                return FAILURE;
                            }

                            strncpy(s_new->filename, f_temp->filename, NAME_SIZE - 1);
                            s_new->filename[NAME_SIZE - 1] = '\0';
                            s_new->word_count = 1;
                            s_new->s_link = m_temp->s_link; /* Insert sub-node at head of sub-list */
                            m_temp->s_link = s_new;
                            m_temp->file_count++;           /* Increment total files for this word */
                        }
                        break;
                    }
                    m_temp = m_temp->m_link; /* Move to next main word node */
                }

                if (!word_found) /* New word in a non-empty bucket */
                {
                    if (create_main_node(&hash[index], temp_word, f_temp->filename) == FAILURE)
                    {
                        fclose(fp);
                        return FAILURE;
                    }
                }
            }
        }

        fclose(fp); /* Close current input file */
        f_temp = f_temp->link; /* Move to next input file */
    }

    return SUCCESS;
}

/* Create a new main node and attach its first sub node */
int create_main_node(m_list **head, const char *word, const char *filename)
{
    s_list *s_new = malloc(sizeof(s_list)); /* Allocate sub node */
    if (s_new == NULL)
    {
        return FAILURE;
    }

    strncpy(s_new->filename, filename, NAME_SIZE - 1);
    s_new->filename[NAME_SIZE - 1] = '\0';
    s_new->word_count = 1; /* Initial occurrence count is 1 */
    s_new->s_link = NULL;

    m_list *m_new = malloc(sizeof(m_list)); /* Allocate main node */
    if (m_new == NULL)
    {
        free(s_new); /* Avoid memory leak if main node allocation fails */
        return FAILURE;
    }

    strncpy(m_new->word, word, WORD_SIZE - 1);
    m_new->word[WORD_SIZE - 1] = '\0';
    m_new->file_count = 1; /* Initially appears in 1 file */
    m_new->s_link = s_new; /* Link sub node to main node */
    m_new->m_link = *head; /* Insert main node at front of bucket list */

    *head = m_new; /* Update bucket head */
    return SUCCESS;
}

/* Return 1 if filename already exists in any sub-node, else 0 */
int is_file_present_db(m_list *hash[], const char *filename)
{
    for (int i = 0; i < HASH_SIZE; i++) /* Scan all hash buckets */
    {
        m_list *m_temp = hash[i];
        while (m_temp != NULL) /* Scan all main nodes */
        {
            s_list *s_temp = m_temp->s_link;
            while (s_temp != NULL) /* Scan all sub nodes */
            {
                if (strcmp(s_temp->filename, filename) == 0)
                {
                    return 1; /* File already indexed */
                }
                s_temp = s_temp->s_link;
            }
            m_temp = m_temp->m_link;
        }
    }
    return 0; /* File not yet indexed */
}

/* Convert string characters to lowercase in place */
void to_lower_case(char *word)
{
    for (int i = 0; word[i] != '\0'; i++)
    {
        word[i] = (char)tolower((unsigned char)word[i]);
    }
}

/* Compute hash index: 0..25 for 'a'..'z', 26 for any other starting character */
int get_hash_index(const char *word)
{
    if (word[0] >= 'a' && word[0] <= 'z')
    {
        return word[0] - 'a'; /* Map 'a'->0, 'b'->1, ..., 'z'->25 */
    }
    return HASH_SIZE - 1;     /* Non-alphabet words go to index 26 */
}
