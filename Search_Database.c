/*
Title: Search_Database in Inverted Search Project
Name: VENU TIPPIREDDY
Date: 06-12-2025
Description: 
    This file contains the function to search for a word in the inverted search database using hashing technique until it finds the word
    and display the files and their respective word counts where the word is found. If the word is not found raise the flag to 1 and return failure status.
*/

#include "main.h"

int search_database(Hash_t hash[])
{
    char word[20]; // Buffer to store the search word
    int i, flag = 1; // Flag to indicate if the word is found or not
    printf("Enter the word : ");
    scanf("%s", word); // Read the word to be searched from user
    // Check all the hash table contents
    for(i=0;i<=26;i++)
    {
        // Check the linked list at each hash index is not empty
        if(hash[i].link != NULL)
        {
            main_node *mtemp = hash[i].link; //Take temporary pointer to traverse the main_node linked list
            // Traverse the main_node linked list
            while(mtemp != NULL)
            {
                if(strcmp(word,  mtemp -> word) == 0)  // Compare the search word with the current main_node word
                {
                    flag = 0; // Word found, set flag to 0
                    printf("The word [ '%s' ] is present in %d files\n", mtemp -> word, mtemp -> file_count); // Print the number of files containing the word
                    Sub_node *stemp = mtemp -> slink; // Take temporary pointer to traverse the sub_node linked list
                    // Traverse the sub_node linked list to display file names and word counts
                    while(stemp != NULL)
                    {
                        printf("In file: %s founds %d times\n", stemp -> file_name, stemp -> word_count ); // Print file name and word count
                        stemp = stemp -> link; // Move to the next sub_node
                    }
                    printf(" \n"); // Print a newline for better readability
                }
                mtemp = mtemp -> mlink; // Move to the next main_node
            }   
        }
    }
    // Check if the word was not found in any file
    if(flag)
    {
        return FAILURE; // Return failure for word not found
    }
    return SUCCESS; // Return success if word is found
}