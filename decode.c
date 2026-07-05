#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include"decode.h"
#include"types.h"
#include"common.h"
//to read and validate command line arguments passed by user
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
	//to check if user passed correct .bmp extension file or not
	char *filename2 = argv[2];
        char *dot2 = strrchr(filename2, '.');   // find last dot in filename

	//to check it is .bmp extension or not
        if (dot2 && strcmp(dot2, ".bmp") == 0)
        {
		
			decInfo->stego_image_file_name = malloc(strlen(argv[2]) +1);
                        if(!decInfo->stego_image_file_name)
                        {
                                return e_failure;
                        }
                        strcpy(decInfo->stego_image_file_name, argv[2]);//if it is .bmp extension copy it it source image file name structure
		
        }
        else//if not a .bmp file return failure
        {
                return e_failure;
        }

	//to check user passed output file or not
        if(argv[3] != NULL)
        {
			decInfo->output_fname = malloc(strlen(argv[3]) +1);
			if(!decInfo->output_fname)
			{
				return e_failure;
			}
                        strcpy(decInfo->output_fname, argv[3]);//if passed copy name of file to structure output_fname
        }
        else
        {

       			decInfo->output_fname = malloc(strlen("e_output") +1);
                        if(!decInfo->output_fname)
                        {
                                return e_failure;
                        }
                        strcpy(decInfo->output_fname, "e_output");//if not passed copy default file name to structure output_fname
        }
	return e_success;
}
//to open file passed by user
Status open_file(DecodeInfo *decInfo)
{
	decInfo->fptr_stego_image = fopen(decInfo->stego_image_file_name, "rb");

    	if (!decInfo->fptr_stego_image)
    	{
        	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_file_name);
        	return e_failure;
    	}
	return e_success;
}
//to decode magic string size
Status decode_magic_string_size(DecodeInfo *decInfo)
{
	//to skip 54 bytes of headder in source file
	fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

        unsigned char size[32];
	//read 32 bytes of data from source file
        if(fread(size, 1, 32, decInfo->fptr_stego_image) != 32)
        {
                return e_failure;
        }
	unsigned int val = 0;
	int i, mask = 0;
	//to decode size by lsb to byte
	for(i=0; i<32; i++)
	{
		val = (val << 1) | size[i] & 1;
	}

	decInfo -> size_magic_string = val;//to store decoded size to structure size magic string
	
	return e_success;
}
//to decode magic string
Status decode_magic_string(DecodeInfo *decInfo)
{
	//dynamic memory allocation to store decoded data based on previous size of magic string size
	char *magic_str = malloc(decInfo->size_magic_string + 1);
	if(!magic_str)
	{
		return e_failure;
	}
	
	char temp[8];
	int i, j=0,k, mask=0, val=0;
	//to decode magic string from lsb to byte
	for(i=0; i<decInfo->size_magic_string; i++)
	{
		//read 8 bytes from source file
		if(fread(temp, 1, 8, decInfo->fptr_stego_image) != 8)
        	{
			free(magic_str);
                	return e_failure;
       	 	}
		val = 0;
		for(j=0; j<8; j++)
		{
			mask = temp[j] & 1;
			val |= (mask << (7-j));
		}
		magic_str[i] = (unsigned char)val;
	}
		magic_str[decInfo->size_magic_string] = '\0';


	//to compare decode magic string is matching with encoded magic string or not
	if(strcmp(magic_str,MAGIC_STRING) != 0)
	{
		free(magic_str);
		return e_failure;
	}
	free(magic_str);
	return e_success;
}     
//to decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo * decInfo)
{

	unsigned char temp[32];
	//to read 32 bytes from source file
        if(fread(temp, 1, 32, decInfo-> fptr_stego_image) != 32)
        {
                return e_failure;
        }
        int i;
	unsigned int val=0;
	//to decode lsb to byte
        for(i=0; i<32; i++)
        {
		int bit = temp[i] & 1;
                val = (val << 1) | bit;
        }
        decInfo->stego_file_extn_size = val;//copy decoded val to structure file extension size
	
        return e_success;
}
//to decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
	int size = decInfo->stego_file_extn_size;
	//dynamic memory allocation to store file extension based on previous decoded file extension size
	char *temp1 = malloc(size+1);
        if(!temp1)
        {
                return e_failure;
        }

        char temp[8];
        int i, j=0,k, mask=0, val;
	//to decode file extension by lsb to byte
        for(i=0; i<size; i++)
        {
                if(fread(temp, 1, 8, decInfo->fptr_stego_image) != 8)
                {
                        free(temp1);
                        return e_failure;
                }
                val = 0;
		k=0;
                for(j=7; j>=0; j--)
                {
                        mask = temp[j] & 1;
                        val |= (mask << k);
                        k++;
              
                }
                temp1[i] = (char)val;
        }
         temp1[size] = '\0';

	decInfo->sec_file_extension = malloc(size + 1);
	if(!decInfo->sec_file_extension)
	{
		free(temp1);
		return e_failure;
	}
	strcpy(decInfo->sec_file_extension, temp1);//copy file extension to structure
	strcat(decInfo->output_fname, temp1);//concatenate extension with output file name
	
	//to open a output file name
	decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
	if(decInfo->fptr_output == NULL)
	{
		printf("Error opening output file\n");
		return e_failure;
	}
	free(temp1);
	return e_success;
}
//to decode secret data size
Status decode_secret_file_size(DecodeInfo *decInfo)
{
	unsigned char temp[32];
	//to read 32 byte 
        if(fread(temp, 1, 32, decInfo-> fptr_stego_image) != 32)
        {
                return e_failure;
        }
        int i;
	unsigned int val=0;
	//lsb to byte to get integer value
        for(i=0; i<32; i++)
        {
                int bit = temp[i] & 1;
		val = (val << 1) | bit;
        }
        decInfo->stego_data_size = val;//to store decoded data size to structure secret data size

        return e_success;
}
//to decode secret data
Status decode_secret_file_data(DecodeInfo *decInfo)
{
	//dynamic memory allocation to store decoded data based on previous decoded size
	int size = decInfo->stego_data_size;
        char *temp1 = malloc(size+1);
        if(!temp1)
        {
                return e_failure;
        }

        char temp[size];
        int i, j=0,k=0, mask=0, val;
	//to decode lsb to byte
        for(i=0; i<size; i++)
        {
                if(fread(temp, 1, 8, decInfo->fptr_stego_image) != 8)
                {
                        free(temp1);
                        return e_failure;
                }
                val = 0;
		k=0;
                for(j=7; j>=0; j--)
                {
                        mask = temp[j] & 1;
                        val |=(mask << k);
                        k++;
                }
                temp1[i] = (char)val;
        }
        temp1[size] = '\0';

	decInfo->stego_Info = malloc(size +1);
	if(!decInfo->stego_Info)
	{
		free(temp1);
		return e_failure;
	}
        strcpy(decInfo->stego_Info, temp1);//to copy decode data to structure stego Info
        free(temp1);

        return e_success;
}	
//do decoding
Status do_decoding(DecodeInfo *decInfo)
{
	if(open_file(decInfo) == e_failure)
	{
		printf("Error opening files!\n");
		return e_failure;
	}
	else
	{
		printf("file opened successfully\n");
	
		if(decode_magic_string_size(decInfo) == e_failure)
		{
			printf("Error while decoding Magic string size\n");
			return e_failure;
		}
		else
		{
			printf("magic string size decoded successfully\n");
			
			if(decode_magic_string(decInfo) == e_failure)
			{
				printf("Error while decoding Magic string\n");
				return e_failure;
			}
			else
			{
				printf("magic string decoded and comapared with old string successfully\n");
			
				if(decode_secret_file_extn_size(decInfo) == e_failure)
				{
					printf("Error while decoding file Extension size\n");
					return e_failure;
				}
				else
				{
					printf("Successfully secret file Extension size decoded\n");
					
					if(decode_secret_file_extn(decInfo) == e_failure)
					{
						printf("Error while decoding file Extension\n");
						return e_failure;
					}
					else
					{
						printf("Successfully secret file Extension decoded\n");
						sleep(1);
						if(decode_secret_file_size(decInfo) == e_failure)
						{
							printf("Error while decoding Secret file size\n");
							return e_failure;
						}
						else
						{
							printf("Successfully Secret file size decoded\n");
						
							if(decode_secret_file_data(decInfo) == e_failure)
							{
								printf("Error while decoding Secret file data\n");
								return e_failure;
							}
							else
							{
								printf("Successfully secret data decoded\n");
								
								fwrite(decInfo->stego_Info, 1, decInfo->stego_data_size, decInfo->fptr_output);
								free(decInfo->stego_image_file_name);
								free(decInfo->output_fname);
								free(decInfo->sec_file_extension);
								free(decInfo->stego_Info);
							}
						}
					}
				}
			}
		}
	}
}

