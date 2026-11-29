#include<stdio.h>
#include<string.h>
#include "view.h"
#include "edit.h"
#include "help.h"

//command line arguments
int main(int argc, char *argv[])
{

    //check proper number of CLAs to perform any operation
    if(argc <= 1)
    {
        printf("Invalid number of Arguments\n");
        printf("Enter \'./a.out -h\' to view the help menu\n");
        return 0;
    }

    //array to store file name
    char file_str[100];
    //if user wants to view information
    if(!(strcmp(argv[1], "-v")))
    {
        //check if the user has entered correct amount of CLAs
        if(argc != 3)
        {
            printf("Invalid number of Arguments\n");
            printf("Enter \'./a.out -h\' to view the help menu\n");
            return 0;
        }
        strcpy(file_str, argv[2]);
        FILE *fptr = fopen(file_str, "r");
        if(fptr == NULL)
        {
            printf("fopen failed\n");//if file opening is unsuccessful
            return 0;
        }
        view(fptr);
    }
    //if user wants to edit the information
    else if(!(strcmp(argv[1], "-e")))
    {
        //check if the user has entered correct amount of CLAs
        if(argc != 5)
        {
            printf("Invalid number of Arguments\n");
            printf("Enter \'./a.out -h\' to view the help menu\n");
            return 0;
        }
        strcpy(file_str, argv[2]);
        FILE *fptr = fopen(file_str, "r");
        if(fptr == NULL)
        {
            printf("fopen failed\n");
            return 0;
        }
        edit(fptr, argv);
        //remove the previous mp3 file
        remove(file_str);
        //rename the temporary file to previous file name
        rename("temp.mp3",file_str);
    }
    //if user wants to open the user manual
    else if(!(strcmp(argv[1], "-h")))
    {
        if(argc != 2)
        {
            printf("Invalid number of Arguments\n");
            printf("Enter \'./a.out -h\' to view the help menu\n");
        }
        else
        help();
        return 0;
    }
    //user entered tags other then the above mentioned
    else
    {
        printf("Invalid option\n");
        printf("Enter \'./a.out -h\' to view the help menu\n");        
        return 0;
    }
}