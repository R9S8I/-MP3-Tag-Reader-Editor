#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "view.h"
#include "edit.h"

void edit_mp3(char *filename, char *tag, char *newdata)
{
    printf("Entered Data:-\n");
    printf("Filename   :- %s\n", filename);
    printf("Tag        :- %s\n", tag);
    printf("New Data   :- %s\n", newdata);
    printf("\n");
    
    // open original MP3 file 
    FILE *src = fopen(filename, "rb");

    if (src == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    // open temporary file 
    FILE *temp = fopen("temp.mp3", "wb");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(src);
        return;
    }

    unsigned char header[10];
    // Read ID3 header 
    if (fread(header, 1, 10, src) != 10)
    {
        printf("Unable to read ID3 header!\n");
        fclose(src);
        fclose(temp);
        return;
    }
    printf("------- %s is opened successfully ------\n", filename);

    printf("\n");
  //  printf("----------------------------------------------------------------------\n");
  // printf("--------- ID3 HEADER ---------\n\n");

    printf("The first 10 bytes of MP3 header are:\n");

 /*   for (int i = 0; i < 10; i++)
    {
        printf("%02X ", header[i]);
    }
    printf("\n"); */

    // Check ID3 signature 
   /* if (header[0] == 'I' && header[1] == 'D' && header[2] == '3')
    {
        printf("The version is : ID3v2.%d\n", header[3]);
    }
    else
    {
        printf("It is NOT an ID3 file!\n");
        fclose(src);
        fclose(temp);
        return;
    }
    printf("\n");*/

    // Calculate ID3 tag size 
    unsigned int id3_tag_size = 0;

    id3_tag_size = ((unsigned int)(header[6] & 0x7F) << 21) |
                   ((unsigned int)(header[7] & 0x7F) << 14) |
                   ((unsigned int)(header[8] & 0x7F) << 7)  |
                   ((unsigned int)(header[9] & 0x7F));

  /*  printf("size meta data in hexa-decimal : %02X %02X %02X %02X\n",header[6], header[7], header[8], header[9]);

    printf("ID3 tag size = %u\n", id3_tag_size);

    printf("The ID3 Header DATA size is : %u bytes\n", 10);
    printf("The old ID3 tag DATA size is : %u bytes\n", id3_tag_size);
    printf("THE  TOTAL OLD ID3 DATA IS : %u bytes\n",id3_tag_size + 10);

    printf("\n");
    printf("--------------------------------------------------------------------------\n");
   */
    // Copy ID3 header to temporary file 

    if (fwrite(header, 1, 10, temp) != 10)
    {
        printf("Unable to write ID3 header to temporary file!\n");
        fclose(src);
        fclose(temp);
        return;
    }
    printf("ID3 header copied to temporary file successfully.\n");
    printf("\n");

    //PROCESS ID3 FRAMES  
    unsigned int processed = 0;

    while (processed + 10 <= id3_tag_size)
    {
        unsigned char frame_header[10];
        // Read frame header 
        if (fread(frame_header, 1, 10, src) != 10)
        {
            printf("Unable to read frame header!\n");

            fclose(src);
            fclose(temp);
            return;
        }
        // Check for ID3 padding 
        if (frame_header[0] == 0)
        {
            printf("ID3 padding detected.\n");
            break;
        }

        // Get frame ID 
        char frame_id[5];
        memcpy(frame_id, frame_header, 4);
        frame_id[4] = '\0';

        // Get frame size 
        unsigned int frame_size;
        frame_size = ((unsigned int)frame_header[4] << 24) |
                     ((unsigned int)frame_header[5] << 16) |
                     ((unsigned int)frame_header[6] << 8)  |
                     (unsigned int)frame_header[7];

       // printf("Frame ID = %s, Frame Size = %u\n",frame_id, frame_size);

        if (processed + 10 + frame_size > id3_tag_size)
        {
            printf("Invalid frame size detected!\n");
            fclose(src);
            fclose(temp);
            return;
        }

        // Allocate frame data 
        unsigned char *frame_data;
        frame_data = malloc(frame_size + 1);
        if (frame_data == NULL)
        {
            printf("Memory allocation failed!\n");
            fclose(src);
            fclose(temp);
            return;
        }
        // Read frame data 
        if (fread(frame_data, 1, frame_size, src) != frame_size)
        {
            printf("Unable to read frame data!\n");

            free(frame_data);
            fclose(src);
            fclose(temp);
            return;
        }
        frame_data[frame_size] = '\0';

        // TARGET FRAME
        if (strcmp(frame_id, tag) == 0)
        {
            printf("\nTarget frame found!\n");

            printf("Frame ID       : %s\n", frame_id);
            printf("Old frame Size : %u\n", frame_size);
            printf("Old frame Data : %s\n", frame_data + 1);

            // New frame size , +1 extra byte is only for '\0' used while printing
            unsigned int new_frame_size = 1 + strlen(newdata);

            unsigned char *new_frame_data = malloc(new_frame_size + 1);

            if (new_frame_data == NULL)
            {
                printf("Memory is not allocated!\n");
                free(frame_data);
                fclose(src);
                fclose(temp);
                return;
            }
            // Preserve encoding byte 
            new_frame_data[0] = frame_data[0];

            // Copy new data
            memcpy(new_frame_data + 1,newdata,strlen(newdata));

            // Null terminate for printing 
            new_frame_data[new_frame_size] = '\0';

            // Create new frame header 
            unsigned char new_frame_header[10];
            memcpy(new_frame_header,frame_header,10);

            // Update frame size 
            new_frame_header[4] = (new_frame_size >> 24) & 0xFF;
            new_frame_header[5] = (new_frame_size >> 16) & 0xFF;
            new_frame_header[6] = (new_frame_size >> 8) & 0xFF;
            new_frame_header[7] =  new_frame_size & 0xFF;

            // Write new frame header 
            if (fwrite(new_frame_header,1,10,temp) != 10)
            {
                printf("Unable to write new frame header!\n");
                free(new_frame_data);
                free(frame_data);
                fclose(src);
                fclose(temp);
                return;
            }
            // Write new frame data 
            if (fwrite(new_frame_data,1,new_frame_size,temp) != new_frame_size)
            {
                printf("Unable to write new frame data!\n");
                free(new_frame_data);
                free(frame_data);
                fclose(src);
                fclose(temp);
                return;
            }
            printf("----------After edit----------\n");
            printf("Frame ID       : %s\n", frame_id);
            printf("Old Frame Size : %u\n", frame_size);
            printf("New Frame Size : %u\n", new_frame_size);
            printf("New Frame Data : %s\n",new_frame_data + 1);

            printf("\n");
            free(new_frame_data);
        }
          //-----NON-TARGET FRAME--------//
        else
        {
            //Copy original frame header
            if (fwrite(frame_header,1,10,temp) != 10)
            {
                printf("Unable to write frame header!\n");
                free(frame_data);
                fclose(src);
                fclose(temp);
                return;
            }
            // Copy original frame data
            if (fwrite(frame_data,1,frame_size,temp) != frame_size)
            {
                printf("Unable to write frame data!\n");
                free(frame_data);
                fclose(src);
                fclose(temp);
                return;
            }
          //  printf("Frame %s is copied unchanged\n",frame_id);
          // printf("\n");
        }
            
        processed += 10 + frame_size;
        free(frame_data);
    }
    // copy reamaining data untill EOF 
    unsigned char buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0)
    {
        if (fwrite(buffer,1,bytes_read,temp) != bytes_read)
        {
            printf("Unable to write remaining data!\n");
            fclose(src);
            fclose(temp);
            return;
        }
    }
    printf("Remaining data(audio-data) of song.mp3 is  copied into temp.mp3 successfully\n");
    fclose(src);
    fclose(temp);

    // Remove original file 
    if (remove(filename) != 0)
    {
        printf("Unable to remove original file!\n");
        return;
    }
    // Rename temporary file 
    if (rename("temp.mp3", filename) != 0)
    {
        printf("Unable to rename temporary file!\n");
        return;
    }
    printf("\nMP3 tag edited successfully!\n");
}