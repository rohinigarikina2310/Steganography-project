#include <stdio.h>
#include <string.h>
#include "common.h"
#include "decode.h"

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if(decInfo->fptr_stego_image == NULL)
    {
        printf("Unable to open stego image\n");
        return e_failure;
    }
    return e_success;
}
Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    *data = 0;
    for(int i = 0; i < 8; i++)
    {
        *data = (*data << 1) | (image_buffer[i] & 1);
    }
    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char decoded_data;
    char magic_string[3];
    rewind(decInfo->fptr_stego_image);
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
    for(int i = 0; i < 2; i++)
    {
        if(fread(image_buffer, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        decode_byte_from_lsb(image_buffer, &decoded_data);
        magic_string[i] = decoded_data;
    }
        magic_string[2] = '\0';
        if (strcmp(magic_string, MAGIC_STRING) == 0)
        {
            return e_success;
        }
    return e_failure;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char decoded_data;

    for (int i = 0; i < 3; i++)
    {
        if (fread(image_buffer, 1, 8,decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        decode_byte_from_lsb(image_buffer, &decoded_data);
        decInfo->extn_secret_file[i + 1] = decoded_data;
    }
    decInfo->extn_secret_file[0] = '.';
    decInfo->extn_secret_file[4] = '\0';

    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    unsigned int size = 0;

    if (fread(image_buffer, 1, 32,
              decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    for (int i = 0; i < 32; i++)
    {
        size = (size << 1) | (image_buffer[i] & 1);
    }

    decInfo->size_secret_file = size;

    return e_success;
}


Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char decoded_data;
    char output_name[100];

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
    {
        return e_failure;
    }

    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        if (fread(image_buffer, 1, 8,decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }

        decode_byte_from_lsb(image_buffer, &decoded_data);

        if (fwrite(&decoded_data, 1, 1,decInfo->fptr_output) != 1)
        {
            return e_failure;
        }
    }

    fclose(decInfo->fptr_output);
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    if (decode_magic_string(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_extn(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_size(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_data(decInfo) == e_failure)
        return e_failure;

    fclose(decInfo->fptr_stego_image);

    return e_success;
}


Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    decInfo->stego_image_fname = argv[2];

    if (strstr(argv[2], ".bmp") == NULL)
    {
        return e_failure;
    }

    if (argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "decoded.txt";
    }

    return e_success;
}

