/*
Title: Display_Database in Inverted Search Project
Name: VENU TIPPIREDDY
Date: 06-12-2025
Description:
    This file contains the function to display the contents of the inverted search database stored in the hash table in
    a readable format, showing each word along with the files it appears in and the respective word counts.
*/
#include "main.h"
void display_database(Hash_t hash[])
{
    int i;
    // Check hash table contents to display
    for(i=0;i<=26;i++)
    {
        // Check if the linked list at each hash index is not empty
        if(hash[i].link != NULL)
        {
            main_node *mtemp = hash[i].link; //Take temporary pointer to traverse the main_node linked list
            // Traverse the main_node linked list
            while(mtemp != NULL)
            {
                printf("[%d] -> [ %s ] -> %d -> ", i, mtemp -> word, mtemp -> file_count); // Print index, word and file count
                Sub_node *stemp = mtemp -> slink; // Take temporary pointer to traverse the sub_node linked list
                // Traverse the sub_node linked list to display file names and word counts
                while(stemp != NULL)
                {
                    printf("%s -> %d -> ", stemp -> file_name, stemp -> word_count); // Print file name and word count
                    stemp = stemp -> link; // Move to the next sub_node
                }
                mtemp = mtemp -> mlink; // Move to the next main_node
                printf(" \n"); // Print a newline for better readability
            }
        }
    }
}