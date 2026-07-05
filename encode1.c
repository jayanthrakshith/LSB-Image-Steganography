#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include "encode1.h"
#include"common.h"
//to get image size
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);

    // Return image capacity
    return width * height * 3;
}

//to open source, secret and output files
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

//To validate the command line Arguments passing by the user to Encode
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{

	//to validate source file argument
	char *filename1 = argv[2];
    	char *dot1 = strrchr(filename1, '.');   // find last dot in filename

	//to check from dot it is .bmp file or not
    	if(dot1 && strcmp(dot1, ".bmp") == 0) 
	{
		//dynamic memory allocation for source file name
		encInfo->src_image_fname = malloc(strlen(argv[2]) +1);
                if(!encInfo->src_image_fname)
                {
                        exit(1);
                }
                strcpy(encInfo -> src_image_fname, argv[2]);//to copy of argument that is file name to structure source image name
	}
        else //if not .bmp file return failure
	{
        	return e_failure;
    	}

	//to validate secret data file argument
	char *filename2 = argv[3];
        char *dot2 = strrchr(filename2, '.');   // find last dot in filename

	//to check the argument is .txt extension or not
        if(dot2 && (strcmp(dot2, ".txt") == 0 || strcmp(dot2, ".c") == 0 || strcmp(dot2, ".log") == 0 || strcmp(dot2, ".msg") == 0 || strcmp(dot2, ".err") == 0))
        {
		//dynamic memory allocation for secret file name
                encInfo->secret_fname = malloc(strlen(argv[3]) +1);
		if(!encInfo->secret_fname)
		{
			exit(1);
		}
		strcpy(encInfo -> secret_fname, argv[3]);//to copy of argument that is file name to structure secret_fname

		strncpy(encInfo -> extn_secret_file,dot2, MAX_FILE_SUFFIX - 1);//to copy file extension to structure extn_secret_file to use for encoding
    		encInfo -> extn_secret_file[MAX_FILE_SUFFIX - 1] = '\0';
        }
        else//if it is not a .txt extension file return failure
        {
                return e_failure;
        }

	//to validate output file argument
	if(argv[4] != NULL)//to check output file passed or not
	{
		char *filename3 = argv[4];
        	char *dot3 = strrchr(filename3, '.');   // find last dot in filename

        	if (dot3 && strcmp(dot3, ".bmp") == 0)
        	{
			//dynamic memory allocation for output file name
                	encInfo->stego_image_fname = malloc(strlen(argv[4]) +1);
                	if(!encInfo->stego_image_fname)
                	{
                        	exit(1);
                	}
                	strcpy(encInfo -> stego_image_fname, argv[4]);//to copy of argument that is file name to structure output image name
			return e_success;
       		}
        	else
        	{
                	return e_failure;
        	}
	}
	else//if output file name is not passed to create output file
	{
			//dynamic memory allocation for output file name
		 	encInfo->stego_image_fname = malloc(strlen("stego.bmp") +1);
                        if(!encInfo->stego_image_fname)
                        {
                                exit(1);
                        }
			strcpy(encInfo -> stego_image_fname,"stego.bmp");//if user not passed argument output file name copy default stego.bmp name to output filename structure
			return e_success;
	}
}

//to check size of secret file
uint get_file_size(FILE *fptr_secret)
{
	fseek(fptr_secret, 0, SEEK_END);//to move file pointer to EOF
	int size = ftell(fptr_secret);//to get current position of file pointer by ftell 
	rewind(fptr_secret);//again to bring file pointer to first position of file
	return size;//return size of secret file	
}

//to check if the source file capacity is more than secret file size
Status check_capacity(EncodeInfo *encInfo)
{
	int src_file_size = get_image_size_for_bmp(encInfo -> fptr_src_image);//function call to get source file size
	encInfo -> size_secret_file = get_file_size(encInfo ->fptr_secret);//function call to get secret file size
	
	if(src_file_size > 54 + strlen("MAGIC_STRING") * 8 + strlen(encInfo -> extn_secret_file) * 8 + 32 + encInfo -> size_secret_file *8)
	{
		return e_success;
	}
	else
	{
		return e_failure;
	}
}
//to copy headder 54 bytes from sorce file to output file
Status copy_bmp_headder(FILE *src, FILE *dest)
{
	char image_buffer[54];
	rewind(src);//to bring file pointer to starting position
	if(fread(image_buffer, 1, 54, src) == 54)//to read 54 bytes from source file
	{
		if(fwrite(image_buffer, 1, 54, dest) == 54)//to write 54 bytes to output file
		{
			return e_success;
		}
		else
		{
			return e_failure;
		}
	}
	else
	{
		return e_failure;
	}
}
//to encode msb bit to lsb bit 
Status encode_byte_to_lsb(char data, unsigned char *image_buffer)
{
	for(int i=0; i<8; i++)
	{	
		unsigned char bit = (data >> (7-i)) & 1;//to get msb bit of data
		image_buffer[i] = (image_buffer[i] & 0xFE) | bit;//to clear lsb bit of current byte and add above msb bit to cleared lsb bit
	}
	return e_success;
}
//to encode size of Magic string
Status encode_magic_string_size(EncodeInfo *encInfo,int size, FILE *fptr_src, FILE *fptr_dest)
{
	char buffer[32];
	//read 32 byte from source file
	if(fread(buffer, 1, 32, fptr_src) != 32)
	{
		return e_failure;
	}
	//to do byte to lsb to encode
	for(int i=0; i<32; i++)
	{
		int bit = (size >> (31-i)) & 1;
		buffer[i] = (buffer[i] & 0xFE) | bit;
	}
	//write encoded 32 bytes to output file
	if(fwrite(buffer, 1, 32, fptr_dest) != 32)
	{
		return e_failure;
	}
	return e_success;
}
//to encode magic string
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
	if(encode_data_to_image(magic_string,strlen(magic_string), encInfo ->fptr_src_image,encInfo ->fptr_stego_image) == e_failure)
	{
		return e_failure;
	}
	return e_success;
}

//to read,encode & write data
Status encode_data_to_image(char *data, int size, FILE *src, FILE *dest)
{

	unsigned char image_buffer[8];
	int i;

	// to read and write size times, if the size is 4 we need to read and write 4*8 = 32bytes
	for(i=0; i<size; i++)
	{
		//read 8 bytes from source file
		if(fread(image_buffer, 1, 8, src) != 8)
		{
			return e_failure;
		}
		//function call to encode 
		encode_byte_to_lsb(data[i], image_buffer);

		//to write encoded 8 bytes to output file
		if(fwrite(image_buffer, 1, 8, dest) != 8)
		{
			return e_failure;
		}
	}
	return e_success;
}
//to encode the size to lab(encode Integer value)
Status encode_size_to_lsb(int data, char *image_buffer)
{
	int i;
	for(i=0; i<32; i++)
        {
		int bit = (data >> (31 - i)) & 1;
        	image_buffer[i] = (image_buffer[i] & 0xFE) | bit;
        }
        return e_success;
}
//to encode secret file extension size
Status encode_secret_file_extn_size(int extn_size, EncodeInfo *encInfo)
{
	char image_buffer[32];
	//to read 32 bytes from source file
	if(fread(image_buffer, 1, 32, encInfo->fptr_src_image) != 32)
	{
		return e_failure;
	}
	//function call size to lsb to encode integer value
	encode_size_to_lsb(extn_size,image_buffer);
	//to write 32 bytes to output file
	if(fwrite(image_buffer, 1, 32, encInfo->fptr_stego_image) != 32)
	{
		return e_failure;
	}
	return e_success;
}
//to encode secret file extension
Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
	if(encode_data_to_image(file_extn, strlen(file_extn), encInfo ->fptr_src_image,encInfo ->fptr_stego_image) == e_failure)
	{
		return e_failure;
	}
	return e_success;
}
//to encode secret file size
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
	
	char image_buffer[32];
	//read 32 bytes from source file
	if(fread(image_buffer, 1, 32, encInfo->fptr_src_image) != 32)
	{
		return e_failure;
	}
	//function call to encode size to lsb to encode integer value
	encode_size_to_lsb(file_size, image_buffer);

	//to write encoded 32 bytes to output file
	if(fwrite(image_buffer, 1, 32, encInfo->fptr_stego_image) != 32)
	{
		return e_failure;
	}
	return e_success;
}
//to encode file data 
Status encode_secret_file_data(EncodeInfo *encInfo)
{
	//dynamic memory allocation read current based on size of secret file
	char *data = malloc(encInfo -> size_secret_file);
	if(!data)
	{
		return e_failure;

	}

	rewind(encInfo -> fptr_secret);//to bring file pointer to current position

	//read content from secret file
	if(fread(data, 1, encInfo -> size_secret_file, encInfo -> fptr_secret) != encInfo->size_secret_file)
	{
		free(data);
		return e_failure;
	}

	//function call to encode
	if(encode_data_to_image(data, encInfo -> size_secret_file, encInfo ->fptr_src_image, encInfo ->fptr_stego_image) == e_failure)
	{
		free(data);
        	return e_failure;
    	}
	free(data);
	return e_success;
}

//copy remaining data from source file to output file
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
	int ch;
	while((ch = fgetc(fptr_src)) != EOF)
	{
		//write byte to byte dest file till EOF
		fputc(ch,fptr_dest);
	}
	return e_success;
}
// do Encoding
Status do_encoding(EncodeInfo *encInfo)
{
	if(open_files(encInfo) == e_failure)
	{
		printf("Error opening files!\n");
		return e_failure;
	}
	else
	{
	printf("Open file Successfully\n");

	if(check_capacity(encInfo) == e_failure)
	{
		printf("capacity of Source file is less than size data to encode!\n");
		return e_failure;
	}
	else
	{
		printf("Successfully capacity checked\n");
	
		if(copy_bmp_headder(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_failure)
		{
			printf("Error while storing headder from Source to destination file!\n");
			return e_failure;
		}
		else
		{
			printf("Successfully headder stored from Source to destination file\n");
			
			if(encode_magic_string_size(encInfo,strlen(MAGIC_STRING), encInfo ->fptr_src_image,encInfo ->fptr_stego_image) == e_failure)
			{
				printf("Error while encoding magic string size!\n");
				return e_failure;
			}
			else
			{
				printf("Successfully magic string size encoded\n");
				
				if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
				{
					printf("Error while encoding Magic string!\n");
					return e_failure;
				}
				else
				{
					printf("Successfully Magic string Encoded\n");
					
					if(encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo) == e_failure)
					{
						printf("Error while Encoding secret file extension size!\n");
						return e_failure;
					}
					else
					{
						printf("successfully encoded secret file extension size\n");
					
						if(encode_secret_file_extn(encInfo -> extn_secret_file, encInfo) == e_failure)
						{
							printf("Error encoding secret file extension!\n");
							return e_failure;
						}
						else
						{
							printf("Successfully encoded secret file extension\n");
					
							if(encode_secret_file_size(encInfo -> size_secret_file,encInfo) == e_failure)
							{
								printf("Error! while Encoding secret file size\n");
								return e_failure;
							}
							else
							{
								printf("Successfully Encoded secret file size!\n");
								
								if(encode_secret_file_data(encInfo) == e_failure)
								{
									printf("Error Encoding secret file data\n");
									return e_failure;
								}
								else
								{
									printf("Successfully Encoded secret file data\n");
									
									if(copy_remaining_img_data(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_failure)
									{
										printf("Error! while copying remaining data to destination file!\n");
										return e_failure;
									}
									else
									{
										printf("Successfully Copied remaining image data!\n");
									
										free(encInfo->src_image_fname);
										free(encInfo->secret_fname);
										free(encInfo->stego_image_fname);
									}

								}
							}
						}
					}
				}
			}
		}
	}
}
}

