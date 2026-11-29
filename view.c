#include<stdio.h>
#include<stdlib.h>
#include<string.h>

unsigned int endianess_conversion(unsigned int size);
void view(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    long int f_size = ftell(fptr);
    
    if(f_size < 10)
    {
        printf("Invalid mp3 file\n");
        return;
    }

    //skip the first 10 bytes as it is header
    fseek(fptr, 10, SEEK_SET);
    int count = 0;// to track how many tags have been read 
    char tag[5];//tag + \0 
    unsigned int size, size1;
    while(count < 6)
    {
        //read tag from file
        fread(tag, 1, 4, fptr);
        tag[4] = '\0';

        //read size which is in big endian format
        fread(&size, 1, 4, fptr);
        //convert it into an integer as it will be stored in little endian format in the machine
        unsigned int size1 = endianess_conversion(size);
        
        //skip the flag bytes and one byte from data as it is the null character
        fseek(fptr, 3, SEEK_CUR);
        
        //create an array of size - 1 bytes to store data
        char data[size1];
        //read data from fptr
        fread(data, 1, size1-1, fptr);
        //chances of garbage values to come

        data[size1-1] = '\0';
        //check for the appropriate tag to print
        if(!(strcmp(tag, "TIT2")))
        {
            printf("Title : %s\n", data);
        }
        else if(!(strcmp(tag, "TPE1")))
        {
            printf("Artist : %s\n", data);
        }
        else if(!(strcmp(tag, "TYER")))
        {
            printf("Year : %s\n", data);
        }
        else if(!(strcmp(tag, "TALB")))
        {
            printf("Album : %s\n", data);
        }
        else if(!(strcmp(tag, "TCON")))
        {
            printf("Genre : %s\n", data);
        }
        else if(!(strcmp(tag, "COMM")))
        {
            printf("Comment : %s\n", data);
        }
        else
        {
            printf("Invalid tag\n");
            return;
        }
        count++;
    }
    fclose(fptr);
}