#include "header.h"

/* Search for target_word directly in its corresponding hash bucket */
int search_database(m_list *hash[], const char *target_word)
{
    char query[WORD_SIZE];
    strncpy(query, target_word, WORD_SIZE - 1); /* Copy search query safely */
    query[WORD_SIZE - 1] = '\0';
    to_lower_case(query);                       /* Match case-insensitively */

    int index = get_hash_index(query); /* Jump straight to target bucket instead of scanning all */
    m_list *m_temp = hash[index];

    while (m_temp != NULL) /* Search only main nodes in this bucket */
    {
        if (strcmp(m_temp->word, query) == 0) /* Exact word match found */
        {
            printf("\nWord '%s' found in %d file(s) [Index: %d]:\n",
                   m_temp->word, m_temp->file_count, index);

            s_list *s_temp = m_temp->s_link;
            while (s_temp != NULL) /* Print every file and count for this word */
            {
                printf("  -> File: %-20s | Count: %d\n",
                       s_temp->filename, s_temp->word_count);
                s_temp = s_temp->s_link;
            }
            return SUCCESS;
        }
        m_temp = m_temp->m_link;
    }

    printf("\nWord '%s' not found in the database.\n", query);
    return FAILURE;
}
