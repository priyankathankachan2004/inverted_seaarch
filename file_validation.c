#include "header.h"

/* Validate extension, existence, non-empty content, and uniqueness of input file */
int validate_file(char *filename, Slist **head)
{
    const char *ext = strrchr(filename, '.'); /* Locate last '.' to check file extension */
    if (ext == NULL || strcmp(ext, ".txt") != 0) /* Reject files that do not end with .txt */
    {
        printf("ERROR: %s is not a .txt file\n", filename);
        return FAILURE;
    }

    FILE *fptr = fopen(filename, "r"); /* Open file in read mode to verify it exists */
    if (fptr == NULL)
    {
        printf("ERROR: %s file not found\n", filename);
        return FAILURE;
    }

    fseek(fptr, 0, SEEK_END); /* Move file pointer to end to measure byte size */
    if (ftell(fptr) == 0)     /* Reject empty (0-byte) files */
    {
        printf("ERROR: %s is empty file\n", filename);
        fclose(fptr);         /* Always close file descriptor before returning */
        return FAILURE;
    }
    fclose(fptr);

    if (check_duplicate(*head, filename) == FAILURE) /* Avoid duplicate file entries in list */
    {
        printf("WARNING: %s is duplicate file\n", filename);
        return FAILURE;
    }

    if (insert_at_last(head, filename) == FAILURE) /* Append valid file to linked list */
    {
        printf("ERROR: Memory allocation failed for %s\n", filename);
        return FAILURE;
    }

    printf("INFO: %s added successfully\n", filename);
    return SUCCESS;
}

/* Check if filename is already present in Slist */
int check_duplicate(Slist *head, char *filename)
{
    while (head != NULL) /* Traverse until end of file list */
    {
        if (strcmp(head->filename, filename) == 0) /* Match found */
        {
            return FAILURE;
        }
        head = head->link; /* Move to next file node */
    }
    return SUCCESS; /* No duplicate found */
}

/* Append new file node at the end of Slist */
int insert_at_last(Slist **head, char *filename)
{
    Slist *new_node = malloc(sizeof(Slist)); /* Allocate node on heap */
    if (new_node == NULL)
    {
        return FAILURE;
    }

    strncpy(new_node->filename, filename, NAME_SIZE - 1); /* Copy file name safely */
    new_node->filename[NAME_SIZE - 1] = '\0';            /* Ensure null termination */
    new_node->link = NULL;

    if (*head == NULL) /* First node in list */
    {
        *head = new_node;
        return SUCCESS;
    }

    Slist *temp = *head;
    while (temp->link != NULL) /* Walk to the last node */
    {
        temp = temp->link;
    }
    temp->link = new_node; /* Link new node at end */

    return SUCCESS;
}
