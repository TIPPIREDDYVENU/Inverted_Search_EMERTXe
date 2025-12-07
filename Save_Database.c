/*
Title: Save_Database in Inverted Search Project
Name: VENU TIPPIREDDY
Date: 06-12-2025
Description:
    This file contains the function to save the current state of the inverted search database into a backup file named "save.txt" 
    in specified format (#index;word;file_count;file_name;word_count;#) for each word in the database.
*/
#include "main.h"
int save_database(Hash_t hash[])
{
    int i;
    char ch = '#';
    FILE *fptr; // File pointer for the backup file
    fptr = fopen("save.txt", "w"); // Open the backup file in write mode
    if(fptr == NULL) // Check if the file was opened successfully
    {
        printf("Memory not allocated\n"); // Print error message for file open failure
        return FAILURE; // Return failure status
    }
    // Check hash table contents and write to file
    for(i=0;i<=26;i++)
    {
        // Check if the linked list at each hash index is not empty
        if(hash[i].link != NULL)
        {
            main_node *mtemp = hash[i].link; // Take temporary pointer to traverse the main_node linked list
            // Traverse the main_node linked list and write data to file
            while(mtemp != NULL)
            {
                fprintf(fptr,"%c%d;%s;%d;",ch, i, mtemp -> word, mtemp -> file_count); // Write in backup file in specified format
                Sub_node *stemp = mtemp -> slink; // Take temporary pointer to traverse the sub_node linked list
                // Traverse the sub_node linked list and write data to file
                while(stemp != NULL)
                {
                    fprintf(fptr,"%s;%d;", stemp -> file_name, stemp -> word_count); // Write in backup file in specified format
                    stemp = stemp -> link; // Move to the next sub_node
                }
                mtemp = mtemp -> mlink; // Move to the next main_node
                fprintf(fptr, "%c\n", ch); // Write '#' to indicate end of entry
            }
        }
    }
    fclose(fptr); // Close the backup file
    return SUCCESS; // Return success status
}