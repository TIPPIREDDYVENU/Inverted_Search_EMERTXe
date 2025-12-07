/*
Title: Update_Database in Inverted Search Project
Name: VENU TIPPIREDDY
Date: 06-12-2025
Description:
    This file contains the function to update the database from a backup file and merge new files into the existing database
    if create database function is provided with a non-empty file list, then it merges those new files into the existing database
    in the process it also removes the files already present in the database from the new file list and only processes the remaining new files.
*/

#include "main.h"

int update_database(Hash_t hash[], Slist **head)
{
    char backup_file[] = "save.txt"; // The backup file name
    FILE *fp = fopen(backup_file, "r"); // Open the backup file in reading mode
    // Check if the file was opened successfully
    if (fp == NULL)
    {
        printf("❌ Error: Could not open the database backup file '%s'\n", backup_file);
        return FAILURE;
    }
    int index, fileCount;
    char word[30];
    char filename[30];
    int wordCount;
    // Read the backup file and reconstruct the database 
    while (fscanf(fp, "#%d;%[^;];%d;", &index, word, &fileCount) == 3)
    {
        main_node *new_main = (main_node *)malloc(sizeof(main_node)); // Allocate memory for new main_node
        if (new_main == NULL) // Check if memory allocation was successful
        {
            printf("Memory allocation failed for main_node in update\n");
            fclose(fp); // Close the file
            return FAILURE;
        }
        new_main -> file_count = fileCount; // Initialize file count
        strcpy(new_main -> word, word); // Copy the word from buffer
        new_main -> slink = NULL; // Initialize slink to NULL
        new_main -> mlink = NULL; // Initialize mlink to NULL
        main_node *curr_m = hash[index].link; // Take temporary pointer to traverse main_node linked list

        // Linking the new main_node to the hash table
        if (curr_m == NULL)
        {
            hash[index].link = new_main; // Link the new main_node to hash[index].link
        }
        else
        {
            while (curr_m -> mlink != NULL) // Traverse to the end of the main_node linked list
            {
                curr_m = curr_m -> mlink; // Move to the next main_node
            }
            curr_m -> mlink = new_main; // Link the new main_node to the last main_node
        }
    
        Sub_node *prev_s = NULL;
        // Read the sub-nodes (file occurrences) for the current main_node from the backup file
        for (int i = 0; i < fileCount; i++)
        {
            // Read filename and word count from the backup file
            if (fscanf(fp, "%[^;];%d;", filename, &wordCount) != 2)
            {
                printf("❌ Error: Premature EOF or read failure while reading sub-nodes.\n");
                fclose(fp);  // Close the file
                return FAILURE; // Return failure status
            }
            // Function call to remove the file from the Slist if it already exists in the database
            if (remove_slist_node(head, filename) == SUCCESS)
            {
                printf("INFO: File '%s' already in database. Removed from new file list.\n", filename);
            }
            
            Sub_node *new_sub = (Sub_node *)malloc(sizeof(Sub_node)); // Allocate memory for new sub_node
            // Check if memory allocation was successful
            if (new_sub == NULL)
            {
                printf("Memory allocation failed for sub_node in update\n");
                fclose(fp); // Close the file
                return FAILURE;
            }
            new_sub -> word_count = wordCount; // Initialize word count
            strcpy(new_sub -> file_name, filename); // Copy the file name from buffer
            new_sub -> link = NULL; // Initialize link to NULL

            // Linking the new sub_node
            if (new_main -> slink == NULL)
            {
                new_main -> slink = new_sub; // Store the new sub_node in slink of main_node
            }
            else
            {
                prev_s -> link = new_sub; // Store the new sub_node at the end of the sub_node linked list
            }
            prev_s = new_sub; // Update previous sub_node pointer with current sub_node
        }
        
        char temp_char;
        // Check for the '#' character indicating end of entry
        if (fscanf(fp, "%c\n", &temp_char) != 1 || temp_char != '#')
        {
             printf("❌ Error: Missing '#' marker or unexpected format after sub-nodes.\n");
             fclose(fp); // Close the file
             return FAILURE;
        }
    }
    // Check if the loop terminated because of an error other than EOF
    if (!feof(fp)) {
        printf("❌ Error: Database file format is incorrect.\n");
        fclose(fp);
        return FAILURE;
    }
    
    fclose(fp); // Close the backup file after reading all entries
    printf("✅ Database loaded from '%s' successfully.\n", backup_file);
    
    // Check if there are new files to be added to the database
    if (*head != NULL)
    {
        printf("INFO: Processing remaining new files in the list...\n"); 
        // Function call to create database with the remaining new files
        if (create_database(*head, hash) == SUCCESS) 
        {
            printf("✅ New files successfully merged into the database.\n");
        }
        else
        {
            printf("❌ Failed to merge new files into the database.\n");
            return FAILURE; // Return failure if merging fails
        }
    }
    else
    {
        printf("INFO: No new files to merge. Database is up to date.\n"); 
    }

    return SUCCESS; // Return success after updating the database
}

// Function definition to remove a file from the Slist (This part is correct)
int remove_slist_node(Slist **head, const char *name)
{
    Slist *curr = *head;
    Slist *prev = NULL;
    // Traverse the list to find the node to remove
    while (curr != NULL)
    {
        if (strcmp(curr -> file, name) == 0) // Check if current file matches the name of the file to remove
        {
            if (prev == NULL) // If it's the head node
            {
                *head = curr -> link; // Update head to the next node
            }
            else
            {
                prev -> link = curr -> link; // Bypass the current node
            }
            free(curr); // Free the memory allocated for the node
            return SUCCESS; // Found and removed
        }
        prev = curr; // Update previous pointer
        curr = curr -> link; // Move to the next node
    }
    return FAILURE; // Not found
} 