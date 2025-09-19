/****************************************************************************************************************************************
 AUTHOR : LOKESH K.M
 DATE : 22/07/2025
 *****************************************************************************************************************************************/
#include "type.h"
#include "view.h"
#include "mp3_edit.h"
int main(int argc, char *argv[])
{
    Music music;
    Mp3EditInfo mp3Edit;

    // Check if command-line arguments are provided
    if (argc > 1)
    {
        // Check the operation type based on the first argument
        OperationType operation = check_operation_type(argv[1]);

        if (operation == edit)
        {
            // If operation is to edit, check if enough arguments are provided
            if (argc >= 5)
            {
                // Read and validate the edit information from command-line arguments
                if (read_and_validate_edit(argv, &mp3Edit) == success)
                {
                    // Edit the mp3 file's information based on user input
                    edit_info(&mp3Edit);
                }
                else
                {
                    printf("ERROR: Invalid edit arguments.\n");
                }
            }
            else
            {
                // Print message if insufficient arguments for edit operation
                printf("ERROR: Insufficient arguments for edit operation.\n");
                printf("USAGE: ./a.out -e -t/-a/-A/-m/-y/-c <newname> <mp3filename>\n");
            }
        }
        else if (operation == view)
        {
            // If operation is to view, validate the mp3 file input
            if (read_and_validate(argc, argv, &music) == failure)
            {
                printf("ERROR: Failed to validate MP3 file.\n");
                return failure;
            }
            // View the mp3 file's information
            viewInfo(&music);
        }
        else if (operation == help)
        {
            // Print the help message to guide the user on how to use the program
            printHelp();
        }
        else
        {
            printf("ERROR: Invalid operation.\n");
        }
    }
    else
    {
        // Print error message and usage instructions if no arguments are provided
        printf("ERROR: Invalid arguments.\n");
        printf("USAGE:\n");
        printf("To view: ./a.out -v <mp3filename>\n");
        printf("To edit: ./a.out -e -t/-a/-A/-m/-y/-c <newname> <mp3filename>\n");
        printf("To get help: ./a.out --help\n");
    }

    return 0;
}

/* Function: check_operation_type */
OperationType check_operation_type(char *argv)
{
    if (strcmp(argv, "-v") == 0)
    {
        return view; // Operation to view the mp3 file info
    }
    else if (strcmp(argv, "-e") == 0)
    {
        return edit; // Operation to edit the mp3 file info
    }
    else if (strcmp(argv, "--help") == 0)
    {
        return help; // Operation to display help message
    }
    return failure; // Return failure if no recognized operation is found
}
