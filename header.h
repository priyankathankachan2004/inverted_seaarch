#ifndef HEADER_H     /* Prevent multiple inclusion of header file */
#define HEADER_H

#include <stdio.h>   /* Standard I/O functions (printf, scanf, fopen, fscanf, fprintf, fgets) */
#include <stdlib.h>  /* Dynamic memory allocation (malloc, free) and conversion (atoi) */
#include <string.h>  /* String manipulation functions (strcmp, strcpy, strncpy, strtok, strrchr, strlen) */
#include <ctype.h>   /* Character classification/conversion (tolower) */

#define SUCCESS   0  /* Status code indicating operation succeeded */
#define FAILURE  -1  /* Status code indicating operation failed */
#define HASH_SIZE 27 /* 26 buckets (0..25) for 'a'..'z' + 1 bucket (26) for non-alphabetic chars */
#define WORD_SIZE 50 /* Max character length for a word */
#define NAME_SIZE 50 /* Max character length for a file name */

/* Singly linked list node holding validated input file names */
typedef struct node
{
    char filename[NAME_SIZE]; /* Input file name */
    struct node *link;        /* Pointer to next file node */
} Slist;

/* Sub-node storing how many times a word appears in a specific file */
typedef struct sub_node
{
    char filename[NAME_SIZE]; /* File where word occurs */
    int word_count;           /* Occurrence count of word in this file */
    struct sub_node *s_link;  /* Pointer to next file sub-node for the same word */
} s_list;

/* Main node storing a unique word and linking to all files containing it */
typedef struct main_node
{
    char word[WORD_SIZE];     /* Unique indexed word (stored in lowercase) */
    int file_count;           /* Total number of files containing this word */
    s_list *s_link;           /* Head of sub-node list (files & counts) */
    struct main_node *m_link; /* Pointer to next main word node in same hash bucket */
} m_list;

/* Function prototypes */
int validate_file(char *filename, Slist **head);
int check_duplicate(Slist *head, char *filename);
int insert_at_last(Slist **head, char *filename);

int create_database(m_list *hash[], Slist *file_head);
void display_database(m_list *hash[]);
int search_database(m_list *hash[], const char *target_word);
int save_database(m_list *hash[]);
int update_database(m_list *hash[], char *backup_file);

int is_file_present_db(m_list *hash[], const char *filename);
void to_lower_case(char *word);
int get_hash_index(const char *word);
int create_main_node(m_list **head, const char *word, const char *filename);

#endif
