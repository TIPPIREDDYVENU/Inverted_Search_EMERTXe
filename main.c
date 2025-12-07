/*********************************************************************************************************************************************
    Title: Inverted Search using Hashing Technique
    Name: VENU TIPPIREDDY
    Date: 06-12-2025
    Description: This Function files contain main function and other helper functions to perform 1. Create Database, 2. Display Database,
    3. Search Database, 4. Save Database, 5. Update Database using hashing technique.
 *********************************************************************************************************************************************/
#include "main.h"

int main(int argc, char *argv[])
{
    Slist *head = NULL;
    Hash_t hash_table[27]; // Create hash table with 27 buckets (A-Z and other characters)
    for (int i = 0; i < 27; i++)
    {
        hash_table[i].index = i; // Initialize index
        hash_table[i].link = NULL; // Initialize linked list head to NULL
    }
    // Validate command-line arguments count 
    if(argc < 2)
    {
        printf("❌ Error, please provide input text files as arguments.\n"); // Error message for insufficient arguments
        return FAILURE; // Exit with failure status
    }
    else
    {
        // Process each command-line argument except argv[0] (program name)
        for(int i=1;i<argc;i++)
        {
            // Check if the file has a .txt extension
            if(strstr(argv[i], ".txt") == NULL)
            {
                printf("❌ Error,  '%s' has invalid extension, please give valid input\n", argv[i]); // Error message for invalid file extension
                continue; // Skip to the next argument
            }
            FILE *fptr = fopen(argv[i], "r"); // Open the file in read mode
            if(fptr == NULL) // Check if the file was opened successfully
            {
                printf("❌ Error, '%s' not found \n", argv[i]);
                continue; // Skip to the next argument
            }
            fseek(fptr, 0, SEEK_END); // Move the file pointer to the end of the file
            long size = ftell(fptr); // Get the current position of the file pointer and store it in size variable
            fclose(fptr); // Close the file after checking its size
            if (size == 0) // Check if the file is empty
            {
                printf("❌ Error, '%s' is empty\n", argv[i]); // Error message for empty file
                continue;
            }
            Slist *temp = head;
            int dup = 0;
            char *current_file = argv[i];
            // Check for duplicate files in the linked list
            while (temp != NULL)
            {
                if (strcmp(temp -> file, current_file) == 0)
                {
                    dup = 1; // Mark as duplicate
                    break;
                }
                temp = temp->link;
            }
            // Check if duplicate file found
            if (dup)
            {
                printf("❌ Error: File '%s' is already in the list\n", current_file); // Error message for duplicate file
                continue; 
            }
            // Insert the valid file into the linked list
            if(insert_at_last(&head, argv[i]) != SUCCESS)
            {
                return FAILURE;
            } 
        }
    }
    // Check if any valid files were added to the list
    if(head == NULL)
    {
        printf("❌ Error, no valid files were provided to create database\n");
        return FAILURE;
    }
    printf("✅ Files were successfully added to list\n"); // Success message for adding files to the list
    int flag = 1, flag1 = 0, flag2 = 0; 
    while(flag)
    {
        int option;
        // Display the main menu
        printf("-------- Main Menu --------\n");
        printf("| ✏️  1. Create Database   |\n| 📺 2. Display Database  |\n| 🔍 3. Search Database   |\n| ⬇️  4. Save Database     |\n| 🔄 5. Update Database   |\n| ❌ 6. Exit              |\n");
        printf("---------------------------\n");
        printf("Enter Choice: ");
        scanf("%d", &option); // Read the option from the user
        getchar(); // Buffer clearing
        // Handle the user's menu choice using  switch cases
        switch(option)
        {
            case 1:
                if(flag1 != 0) // Check if database is already created
                {
                    printf("Info , Database already exists\n");
                }
                else
                {
                    // Function call to create the database
                    if(create_database(head, hash_table) == SUCCESS)
                    {
                        printf("✅ Database creation is successfully done.\n");
                        flag1 = 1; // Mark database as created
                        flag2 = 1; // Mark database as saved and updated
                    }
                    else
                    {
                        printf("❌ Database creation failed.\n"); //Print error message database creation fails
                    }
                }
                break;
            case 2:
                printf("------------------------\n");
                printf("|  Display DataBase    |\n");
                printf("------------------------\n");
                display_database(hash_table); // Function call to display the database
                printf("\n✅ Display Database Done \n");
                printf("\n");
                break;
            case 3:
                // Function call to search the database
                if(search_database(hash_table) == SUCCESS)
                {
                    printf("✅ Word found successfully in Database\n");
                }
                else
                {   
                    printf("❌ Word not found in Database\n");
                }
                break;
            case 4:
                // Check if database is created and updated before saving
                if(flag1 == 1 && flag2 == 1)
                {
                    // Function call to save the database
                    if(save_database(hash_table) == SUCCESS)
                    {
                        printf("✅ Saving the database is done successfully\n");
                    }
                    else
                    {
                        printf("❌ Saving the database is failed\n");
                    }
                }
                else
                {
                    // Print message if database is not created or updated
                    printf("🚫 Saving the Database is not possible, because of creation of database is not done\n"); 
                }
                break;
            case 5:
                // Function call to update the database
                if (flag1 == 1)
                {
                    printf("Info, Database is already created. Update operation is not required.\n");
                }
                else
                {
                    if (update_database(hash_table, &head) == SUCCESS)
                    {
                        flag2 = 1; // Mark database as updated
                        flag1 = 1; // Mark as database created
                        printf("✅ Update Database Done Successfully \n");
                    }
                    else
                    {
                        printf("❌ Update Database Failed\n");
                    }
                }
                break;
            case 6:
                // Exit the program
                printf("Exiting...\n");
                flag = 0;
                break;
            default :
                // Print message for invalid choice
                printf("❌ Invalid Choice\n");
                break;
        }
    }

}
// Function to insert a new file at the end of the linked list
int insert_at_last(Slist **head, char *file)
{
    Slist *new = malloc(sizeof(Slist)); // Allocate memory for new node
    if(new == NULL)
    {
        printf("Memory alloctaion not done\n"); // Error message for memory allocation failure
        return FAILURE; // Return failure status
    }
    strcpy(new -> file , file); // Update the file name in the new node
    new -> link = NULL; // Initialize the link of the new node to NULL
    // Check if the linked list is empty
    if(*head == NULL)
    {
        *head = new; // Update head pointer to the new node
        return SUCCESS; // Return success 
    }
    else
    {
        Slist *temp = *head; // Take temporary pointer to traverse the list
        // Traverse to the end of the linked list
        while(temp -> link != NULL)
        {
            temp = temp -> link; // Move to the next node link
        }
        temp -> link = new; // Update the last node link to point to the new node
        return SUCCESS; // Return success status
    }
}
