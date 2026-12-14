#include "header.h"

/* Display all indexed words, file counts, file names, and per-file word counts */
void display_database(m_list *hash_t[])
{
    int has_entries = 0; /* Track whether database has at least one word */

    printf("\n+-------+--------------------+------------+--------------------+------------+\n");
    printf("| INDEX | WORD               | FILE COUNT | FILE NAME          | WORD COUNT |\n");
    printf("+-------+--------------------+------------+--------------------+------------+\n");

    for (int i = 0; i < HASH_SIZE; i++) /* Iterate over all 27 hash buckets */
    {
        m_list *m_temp = hash_t[i];

        while (m_temp != NULL) /* Iterate over all words in bucket i */
        {
            has_entries = 1;
            int row_index = 0;
            s_list *s_temp = m_temp->s_link;

            while (s_temp != NULL) /* Print each file entry for this word */
            {
                if (row_index == 0) /* First row shows index, word, and total file count */
                {
                    printf("| %-5d | %-18s | %-10d | %-18s | %-10d |\n",
                           i, m_temp->word, m_temp->file_count,
                           s_temp->filename, s_temp->word_count);
                }
                else /* Additional files for same word align under file name & word count */
                {
                    printf("| %-5s | %-18s | %-10s | %-18s | %-10d |\n",
                           "", "", "", s_temp->filename, s_temp->word_count);
                }

                s_temp = s_temp->s_link; /* Move to next file sub-node */
                row_index++;
            }

            printf("+-------+--------------------+------------+--------------------+------------+\n");
            m_temp = m_temp->m_link; /* Move to next main word node */
        }
    }

    if (!has_entries) /* Inform user if nothing is indexed yet */
    {
        printf("| Database is empty. Create or update the database first.                     |\n");
        printf("+---------------------------------------------------------------------------+\n");
    }
}
