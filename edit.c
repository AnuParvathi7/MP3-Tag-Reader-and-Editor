#include<stdio.h>
#include<string.h> 
#include<stdlib.h> 

unsigned int endianess_conversion(unsigned int size);
void edit(FILE *fptr, char *argv[]) 
{ 
    //open temporary file to write into
    FILE *fp = fopen("temp.mp3", "w");
    if(fp == NULL)
    {
        printf("fopen failed\n");
        return;
    }
    //create an array to copy the header into
    char arr[10]; 
    fread(arr, 10, 1, fptr); //read header from source
    fwrite(arr, 10, 1, fp); //write header into temporary file
    
    //created arrays to store tag, flag, data
    char tag[5], flag[3]; 
    unsigned int size, size1; 
    int found = 0;
    
    //loop until you get the matching tag for the user entered one
    do
    { 
        //read tag and write into array tag
        fread(tag, 1, 4, fptr);
        tag[4] = '\0'; 

        //read size
        fread(&size, 1, 4, fptr); 

        //convert into little endian
        size1 = endianess_conversion(size);

        //read flag
        fread(flag, 1, 3, fptr); 

        //array to write data into
        char data[size1-1]; 
        fread(data, 1, size1 - 1, fptr);

        //array to store the tag names
        char tag_name[5];
        
        //compare user-given tag and proper tags of information, if same copy into tag_name
        if(!(strcmp(argv[3], "-t"))) 
        { 
            strcpy(tag_name, "TIT2"); 
        } 
        else if(!(strcmp(argv[3], "-a"))) 
        { 
            strcpy(tag_name, "TPE1"); 
        } 
        else if(!(strcmp(argv[3], "-y")))
        { 
            strcpy(tag_name, "TYER"); 
        } 
        else if(!(strcmp(argv[3], "-A"))) 
        { 
            strcpy(tag_name, "TALB"); 
        } 
        else if(!(strcmp(argv[3], "-g"))) 
        { 
            strcpy(tag_name, "TCON"); 
        } 
        else if(!(strcmp(argv[3], "-c"))) 
        { 
            strcpy(tag_name, "COMM");
        } 
        else 
        { 
            printf("Invalid tag\n"); 
            return; 
        } 

        //check if tag_name is same as the tag in the mp3 file, if same
        if(!(strcmp(tag_name, tag)))
        {
            found++;
            //write tag into temporary file
            fwrite(tag, 1, 4, fp); 

            //find the size of new data + 1 byte for null character
            size1 = strlen(argv[4]) + 1; 
         
            //convert into big endian
            size = endianess_conversion(size1);
            
            char new_data[size1 - 1];
            strcpy(new_data, argv[4]);
            //write size into temporary file
            fwrite(&size, 1, 4, fp); 

            //write flag into temporary file
            fwrite(flag, 1, 3, fp); 

            //write size1 bytes of data into temporary file
            fwrite(new_data, 1, size1-1, fp); 

            //at a time only 1 information is to be edited, therefore come out from the loop
            break; 
        } 
        //if tag_name is not same as the tag in the mp3 file
        else{
        fwrite(tag, 1, 4, fp); 
        fwrite(&size, 1, 4, fp); 
        fwrite(flag, 1, 3, fp); 
        fwrite(data, 1, size1-1, fp); 
        }
    }while(found != 1);

    int ch;
    //if the tag to edit is found, copy all other informations until end of file directly int0 the temporary file
    while((ch = fgetc(fptr)) != EOF) 
    { 
        fputc(ch, fp); 
    }
    printf("Edit completed\n");
    //close both files 
    fclose(fptr);
    fclose(fp); 
}