/*
Jayanth Rakshith K
Batch: 25017A
*/

#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include "encode1.h"
#include "types.h"
#include"decode.h"
void Error_msg1();
void Error_msg2();
//to check user send -e for encode and -d for decode or not
OperationType check_operation_type(int argc, char *argv[])
{

	//to check argument is -e or -d
	if(strcmp(argv[1],"-e") == 0)
	{
		if(argc < 4 || argc > 5)
		{
			Error_msg2();
			exit(1);//to exit 
		}
		return e_encode;
	}
	else if(strcmp(argv[1],"-d") == 0)
	{
		if(argc < 3 || argc > 4)
                {
                        Error_msg2();
                        exit(1);//to exit
                }
		return e_decode;
	}
	else
	{
		return e_unsupported;
	}
}

int main(int argc, char *argv[])
{
     OperationType res = check_operation_type(argc,argv);
    if(res  == e_encode)
    {
	    
	    printf("Encode Starting........\n");
	    EncodeInfo encInfo;

	    if(read_and_validate_encode_args(argv, &encInfo) == e_success)
	    {
		    printf("read and validate successfully\n\n");
		    sleep(1);
		    if(do_encoding(&encInfo) == e_success)
		    {
			    printf("Encoding done Successfully!\n");
		    }
		    else
		    {
			    printf("Error Encoding Incomplited!\n");
			    return e_failure;
		    }
	    }
	    else
	    {
		    Error_msg2();
		    return e_failure;
	    }
    }
    else if(res == e_decode)
    {
	    printf("Decode Starting........\n");
	    DecodeInfo decInfo;

	    if(read_and_validate_decode_args(argv, &decInfo) == e_success)
	    {
		    printf("Decode arguments read and validate successfully!\n\n");
		    sleep(1);
		    if(do_decoding(&decInfo) == e_success)
		    {
			    printf("decoding done Successfully!\n");
		    }
		    else
		    {
			    printf("Error Decoding Failed!\n");
			    return e_failure;
		    }
    	    }
	    else
	    {
		    Error_msg2();
		    return e_failure;
	    }
	    
    }
    else
    {
	    Error_msg1();
	    return e_failure;
    }
    
    return 0;
}
//to print Error message if user not passed -e for encode and -d for decode
void Error_msg1()
{
	int i;
	printf("\nError:  Entered Wrong commands!\n");
        for(i=0; i<50; i++)
        {
                printf("=");
        }
        printf("\n");

	printf("INFO : Please pass the Valid Arguments!\n");

	for(i=0; i<50; i++)
        {
                printf("=");
        }
        printf("\n");

	printf("For Encoding use Argument 2 is -e\n");
	printf("For Decoding use Argument 2 is -d\n");

	for(i=0; i<50; i++)
        {
                printf("=");
        }
        printf("\n");
}
//to print Error, if user passed less number of commands
void Error_msg2()
{
	int i;
	printf("\nError:  Entered Wrong commands!\n");
	for(i=0; i<120; i++)
	{
		printf("=");
	}
	printf("\n");
	printf("INFO :Please pass The Valid Arguments\n");
	for(i=0; i<120; i++)
        {
                printf("=");
        }
        printf("\n");
	printf("To do Encoding pass Arguments like : ./a.out  -e  Source_Image_File  Secret_Data_File  [Output_file]\n");
	printf("To do Decoding pass Arguments like : ./a.out  -d  Secret_Data_Encoded_file  [output_file]->without Extension\n");
	for(i=0; i<120; i++)
        {
                printf("=");
        }
        printf("\n");
}


