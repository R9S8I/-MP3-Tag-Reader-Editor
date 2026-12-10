#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "view.h"
int count = 0;
void display(int size, FILE *fptr)
{
    unsigned char *frame_data;

    frame_data = malloc(size);

    if (frame_data == NULL)
    {
        printf("memeory allocation is failed");
        fclose(fptr);
        return;
    }
    for (size_t i = 0; i < size - 1; i++)
    {
        fread(&frame_data[i], 1, 1, fptr);
        printf("%c", frame_data[i]);
    }
    printf("\n");
    free(frame_data);
}
void view_mp3(char *filename)
{
    printf("-------Viewing file :- %s------------\n", filename);

    FILE *fptr = fopen(filename, "rb");
    unsigned char header[10];

    if (fptr == NULL)
    {
        printf("Unable to open the file!");
        return;
    }
    // fread(header,1,10,fptr); // this to read 1st 10bytes of header file
    if (fread(header, 1, 10, fptr) != 10)
    {
        printf("unable to read ID3 - Header ");
        fclose(fptr);
        return;
    }

    printf("-------%s is opened sucessfully------\n", filename);

    printf("\n");
    /* printf("----------------------------------------------------------------------\n");

     printf("-------ID3-HEADRE FILE---------\n");
     printf("\n");
     printf("The 1st 10bytes of mp3 Header are :- \n");
     for(int i=0;i<10;i++)
     {
         printf("%02X ",header[i]);
     }
     printf("\n");
     printf("\n");

     if(header[0]=='I' && header[1]=='D' && header[2]=='3')
     {
         printf("The version is : ID3v2.%d\n",header[3]);
     }
     else
     printf("It is Not ID3\n");

     printf("\n");

     unsigned int tag_size=0;
     tag_size = (((header[6] & 0x7F) << 21) | ((header[7] & 0x7F) << 14) | ((header[8] & 0x7F) << 7) | ((header[9] & 0x7F)));

     printf("The ID3 Header DATA size is %d-BYTES\n",10);
     printf("The  ID3 tag DATA size  is %d-BYES\n",tag_size);
     printf(":. THE TOTAL ID3 DATA IS :: %d-BYTES\n",tag_size+10);

     printf("\n");

     printf("--------------------------------------------------------------------------\n");
 */

    printf("--------------ID3-TAGs------------\n");
    //----------TO READ EACH FRAME DATA-------------------//
    // unsigned int bytes_current=0;
    // bytes_current+=10+frame_size;
    // while(bytes_current<tag_size)

    for (int i = 0; i < 8; i++)
    {
        unsigned char frame_header[8];
        fread(frame_header, 1, 8, fptr);
        /*for(int i=0;i<10;i++)
         {
             printf("%02X ",frame_header[i]);
         }
         printf("\n");
         */
        unsigned char frame_id[5];

        memcpy(frame_id, frame_header, 4);
        frame_id[4] = '\0';
        // printf("%s",frame_id);

        unsigned int frame_size = 0;

        frame_size = (frame_header[4] << 24) | (frame_header[5] << 16) | (frame_header[6] << 8) | frame_header[7];
        // printf("%d\n",frame_size);
        fseek(fptr, 3, SEEK_CUR);
        // unsigned int bytes_current=0;
        // bytes_current+=10+frame_size;

        if (strcmp(frame_id, "TIT2") == 0)
            printf("Title      :-> ");

        else if (strcmp(frame_id, "TPE1") == 0)
            printf("Artist     :-> ");

        else if (strcmp(frame_id, "TALB") == 0)
            printf("Album      :-> ");

        else if (strcmp(frame_id, "TYER") == 0)
            printf("Year       :-> ");

        else if (strcmp(frame_id, "TCON") == 0)
            printf("Genre      :-> ");

        else if (strcmp(frame_id, "COMM") == 0)
            printf("Comment    :-> ");

        else if (strcmp(frame_id, "TPUB") == 0)
            printf("Publisher  :-> ");

        else if (strcmp(frame_id, "TCOM") == 0)
            printf("Composer   :-> ");
        display(frame_size, fptr);
    }
    fclose(fptr);
}