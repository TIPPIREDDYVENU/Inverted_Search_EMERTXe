/*
Title: Create_Datbase in Inverted Search Engine Project
Name: VENU TIPPIREDDY
Date: 06-12-2025
Description: 
    This function creates a database (inverted index) from a list of files.
    It reads each file, extracts words, and stores in hash table based on index with
    main nodes (words) and sub-nodes (file occurrences and counts).
*/
#include "main.h"
int create_database(Slist *head, Hash_t hash[])
{
    int index; 
    if(head == NULL) // Check if the file list is empty
    {
        printf("❌ Error, file list is empty, cannot create datbase\n");
        return FAILURE;
    }
    Slist *temp = head; // Temporary pointer to traverse the file list
    // Traverse through each file in the linked list
    while(temp != NULL)
    {
        char *curr_file = temp -> file; // Store the temporary file in curr_file
        FILE *fptr = fopen(curr_file, "r"); // Open the current file in reading mode
        if(fptr == NULL) // Check if the file opened successfully
        {
            printf("❌ Error: Could not open the file '%s' in reading mode \n", curr_file);
            temp = temp -> link; // Move to the next file in the list
            continue; // Skip to the next iteration if file opening fails
        }
        // Check process the file if opened successfully
        else
        {
            printf("🟢 Proccessing file: %s\n", curr_file);
            char word_buff[30]; // Take a buffer to store each word read from the file
            // Read each word from the file until it reaches to end of file (EOF)
            while(fscanf(fptr, "%29s", word_buff) != EOF)
            {
                if(isupper(word_buff[0])) // Check if the first character is uppercase
                {
                    index = word_buff[0] - 'A'; // Calculate index for uppercase letters
                }
                else if(islower(word_buff[0])) // Check if the first character is lowercase
                {
                    index = word_buff[0] - 'a'; // Calculate index for lowercase letters
                }
                else
                {
                    index = 26; // Index for non-alphabetic characters
                }
                main_node *temp1 = hash[index].link; // Take temporary pointer to store the hash[index].link;
                main_node *prev1 = NULL; // Take previous pointer for main_node initialized to NULL
                int flag1 = 0; // Flag to check if the word already exists in main_node
                // Traverse through the main_node linked list to find the word
                while(temp1 != NULL)
                {
                    if(strcmp(temp1 -> word, word_buff) == 0) // Check if the word already exists in main_node
                    {
                        flag1 = 1; // Set flag to 1 if word is found
                        break; // Break the loop if word is found
                    }
                    prev1 = temp1; // Update previous pointer
                    temp1 = temp1 -> mlink; // Move to the next main_node
                }
                //Check if the word exists in main_node
                if(flag1)
                {
                    Sub_node *temp2 = temp1 -> slink; // Take temporary pointer to store the sub_node linked list
                    Sub_node *prev2 = NULL; // Take previous pointer for sub_node initialized to NULL
                    int flag2 = 0; // Flag to check if the file already exists in sub_node
                    // Traverse through the sub_node linked list to find the file
                    while(temp2 != NULL)
                    {
                        if(strcmp(temp2 -> file_name, curr_file) == 0) // Check if the file already exists in sub_node
                        {
                            flag2 = 1; // Set flag to 1 if file is found
                            break; // Break the loop if file is found
                        }
                        prev2 = temp2; // Update previous pointer
                        temp2 = temp2 -> link; // Move to the next sub_node
                    }
                    if(flag2)
                    {
                        temp2 -> word_count++; // Increment the word count if file is found
                    }
                    else
                    {
                        Sub_node *new_sub = (Sub_node *)malloc(sizeof(Sub_node)); // Allocate memory for new sub_node
                        if(new_sub == NULL) // Check if memory allocation was successful
                        {
                            printf("Memory allocation failed for sub_node\n");
                            fclose(fptr); // Close the file
                            return FAILURE; // Return failure if memory allocation fails
                        }
                        new_sub -> word_count = 1; // Initialize word count to 1
                        strcpy(new_sub -> file_name , curr_file); // Copy the current file name to new sub_node
                        new_sub -> link = NULL; // Initialize link to NULL
                        
                        prev2 -> link = new_sub; // Link the new sub_node to the previous sub_node
                        temp1 -> file_count++; // Increment the file count in main_node
                    }
                }
                else
                {
                    main_node *new_main = (main_node *)malloc(sizeof(main_node)); // Allocate memory for new main_node
                    if(new_main == NULL) // Check if memory allocation was successful
                    {
                        printf("memory allocation failed for main_node\n"); // Print error message
                        fclose(fptr); // Close the file
                        return FAILURE; // Return failure if memory allocation fails
                    }
                    Sub_node *new_sub = (Sub_node *)malloc(sizeof(Sub_node)); // Allocate memory for new sub_node
                    if(new_sub == NULL)
                    {
                        printf("Memory allocation failed for sub_node\n"); // Print error message
                        free(new_main); // Free previously allocated main_node memory
                        fclose(fptr); // Close the file
                        return FAILURE;
                    }
                    new_sub -> word_count = 1; // Initialize word count to 1
                    strcpy(new_sub -> file_name , curr_file); // Copy the current file name to new sub_node
                    new_sub -> link = NULL; // Initialize link to NULL

                    new_main -> file_count = 1; // Initialize file count to 1
                    strcpy(new_main -> word, word_buff); // Copy the word to new main_node
                    new_main -> slink = new_sub; // Link the new sub_node to new main_node
                    new_main -> mlink = NULL; // Initialize mlink to NULL
                    // Check if it's the first main_node in the hash index
                    if(hash[index].link == NULL)
                    {
                        hash[index].link = new_main; // Link the new main_node to hash[index].link
                    }
                    else
                    {
                        prev1 -> mlink = new_main; // Link the new main_node to the previous main_node
                    }
                }  
            }
            fclose(fptr); // Close the file after processing
        }
        temp = temp -> link; // Move to the next file in the list
    }
    return SUCCESS; // Return success after creating the database
}