#include"types.h"
#ifndef DECODE_H
#define DECODE_H

typedef struct _DecodeInfo
{
    /* Stego Image info */
    uint size_magic_string;
    char *dec_magic_string;

    char *stego_image_file_name;
    FILE *fptr_stego_image;

    uint stego_file_extn_size;
    char *sec_file_extension;

    uint stego_data_size;
    char *stego_Info;
    

    /* ouput File Info */
    char *output_fname;
    FILE *fptr_output;
    long size_output_file;


} DecodeInfo;

//declartion for read and validate command line arguments
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

//declartion for to do decoding
Status do_decoding(DecodeInfo *decInfo);

//declartion to open a files functions
Status open_file(DecodeInfo *decInfo);

//declaration to decode magic string size
Status decode_magic_string_size(DecodeInfo *decInfo);

//declartion to decode magic string
Status decode_magic_string(DecodeInfo *decInfo);

//declartion to decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo * decInfo);

//declaration to decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo);

//declaration to decode secret data size
Status decode_secret_file_size(DecodeInfo *decInfo);

//declaration to decode secret data
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif
