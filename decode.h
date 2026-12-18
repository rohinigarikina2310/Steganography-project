#include <stdio.h>
#ifndef DECODE_H
#define DECODE_H

#include "types.h"

#define MAX_SECRET_BUF_SIZE 1
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    char  *stego_image_fname;
    FILE *fptr_stego_image;

    char *output_fname;
    FILE  *fptr_output;

    char extn_secret_file[MAX_FILE_SUFFIX + 1];
    long size_secret_file;
} DecodeInfo;

OperationType check_operation_type(char *argv[]);
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
Status decode_byte_from_lsb(char *image_buffer, char *data);

#endif