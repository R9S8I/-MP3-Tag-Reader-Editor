#include <stdio.h>
#include<string.h>

#include "view.h"
#include "edit.h"

void help(void)
{
    printf("\nView:\n");
    printf("./a.out -v <file_name>\n");

    printf("\nEdit:\n");
    printf("./a.out -e -t <new_title> <file_name>\n");
    printf("./a.out -e -a <new_title> <file_name>\n");
    printf("./a.out -e -A <new_title> <file_name>\n");
    printf("./a.out -e -y <new_title> <file_name>\n");
    printf("./a.out -e -g <new_title> <file_name>\n");
    printf("./a.out -e -c <new_title> <file_name>\n");
    printf("./a.out -e -p <new_title> <file_name>\n");
    printf("./a.out -e -C <new_title> <file_name>\n");
}

int main(int argc, char *argv[])
{
    printf("argc = %d\n", argc);

    if(argc<3)
    {
        printf("Invalid aruguments!\n");
        printf("please enter valid arugumrnts\n");
        return 0;
    }

    if(strcmp(argv[1],"-h")==0)
    {
        printf("WE ARE IN HELP OPERATION\n");
        help();
        return 0;
    }
    else if(strcmp(argv[1],"-v")==0)
    {
        printf("WE ARE IN VIEW OPERATION\n");
        view_mp3(argv[2]);
    }
    else if( strcmp(argv[1],"-e")==0)
    {
       printf("WE ARE IN EDIT OPERATION\n");

        if(argc<5)
        {
            printf("please enter a valid argument as below:-\n");
            printf("./a.out -e <tag>\"-t/-a/-A/-y/-c/-g\"   <new_data>  <file_name>  \n");
            return 0;
        }
        //printf("argc = %d\n",argc);

        if(strcmp(argv[2],"-t")==0)
        edit_mp3(argv[4],"TIT2",argv[3]);

        else if(strcmp(argv[2],"-a")==0)
        edit_mp3(argv[4],"TPE1",argv[3]);

        else if(strcmp(argv[2],"-A")==0)
        edit_mp3(argv[4],"TALB",argv[3]);

        else if(strcmp(argv[2],"-y")==0)
        edit_mp3(argv[4],"TYER",argv[3]);

        else if(strcmp(argv[2],"-c")==0)
        edit_mp3(argv[4],"TCOM",argv[3]);

        else if(strcmp(argv[2],"-g")==0)
        edit_mp3(argv[4],"TCON",argv[3]);

        else
        printf("Unknow Tag!");
        
    }
    else 
    {
        printf("invalid operation\n");
    }

    return 0;
}