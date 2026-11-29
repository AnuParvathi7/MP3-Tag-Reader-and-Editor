#include<stdio.h>
void help()
{
    printf("--------------------------------------------------------------------------------\n");
    printf("\t\t\t\tMP3 Tag Reader\n");
    printf("--------------------------------------------------------------------------------\n\n");

    printf("1. View informations\n");
    printf("\t\t ./a.out -v file_name\n");

    printf("1. Edit information\n");
    printf("\t\t ./a.out -e file_name choice \"new_value\"\n");
    printf("Choices to edit: \n");
    printf("\t\ta.  -t for Title\n");
    printf("\t\tb.  -a for Artist\n");
    printf("\t\tc.  -y for Year\n");
    printf("\t\td.  -A for Album\n");
    printf("\t\te.  -g for Genre\n");
    printf("\t\tf.  -c for Comment\n");
}