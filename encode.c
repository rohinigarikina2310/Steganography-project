
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "encode.h"
#include "types.h"

/* Get image size */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    fseek(fptr_image, 18, SEEK_SET);

    fread(&width, sizeof(uint), 1, fptr_image);
    fread(&height, sizeof(uint), 1, fptr_image);

    return width * height * 3;
}

/* Open files */
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    if (encInfo->fptr_src_image == NULL)
    {
        printf("Unable to open source image\n");
        return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    if (encInfo->fptr_secret == NULL)
    {
        printf("Unable to open secret file\n");
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    if (encInfo->fptr_stego_image == NULL)
    {
        printf("Unable to create output image\n");
        return e_failure;
    }

    return e_success;
}

/* Get file size */
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);

    return size;
}

/* Copy BMP header */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];

    rewind(fptr_src_image);

    if (fread(header, 1, 54, fptr_src_image) != 54)
        return e_failure;

    if (fwrite(header, 1, 54, fptr_dest_image) != 54)
        return e_failure;

    return e_success;
}

/* Encode one byte into image LSB */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) |
                          ((data >> (7 - i)) & 1);
    }

    return e_success;
}

/* Encode data into image */
Status encode_data_to_image(char *data, int size,
                            FILE *fptr_src_image,
                            FILE *fptr_stego_image)
{
    char image_buffer[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(image_buffer, 1, 8, fptr_src_image) != 8)
            return e_failure;

        encode_byte_to_lsb(data[i], image_buffer);

        if (fwrite(image_buffer, 1, 8, fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

/* Encode magic string */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    return encode_data_to_image((char *)magic_string,
                                strlen(magic_string),
                                encInfo->fptr_src_image,
                                encInfo->fptr_stego_image);
}

/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    return encode_data_to_image((char *)file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image);
}

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];

    if (fread(image_buffer, 1, 32, encInfo->fptr_src_image) != 32)
        return e_failure;

    for (int i = 0; i < 32; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) |
                          ((file_size >> (31 - i)) & 1);
    }

    if (fwrite(image_buffer, 1, 32, encInfo->fptr_stego_image) != 32)
        return e_failure;

    return e_success;
}

/* Encode secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;

    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        if (encode_data_to_image(&ch, 1,
                                 encInfo->fptr_src_image,
                                 encInfo->fptr_stego_image) == e_failure)
            return e_failure;
    }

    return e_success;
}

/* Copy remaining image data */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
            return e_failure;
    }

    return e_success;
}

/* Check image capacity */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file =
        get_file_size(encInfo->fptr_secret);

    /* Magic string + extension length + file size + secret data */
    uint required_size =
        (strlen(MAGIC_STRING) * 8) +
        (strlen(encInfo->extn_secret_file) * 8) +
        32 +
        (encInfo->size_secret_file * 8);

    if (encInfo->image_capacity >= required_size)
        return e_success;

    return e_failure;
}

/* Perform encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_failure)
        return e_failure;

    if (check_capacity(encInfo) == e_failure)
        return e_failure;

    if (copy_bmp_header(encInfo->fptr_src_image,
                        encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_extn(encInfo->extn_secret_file,
                                encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_size(encInfo->size_secret_file,
                                encInfo) == e_failure)
        return e_failure;

    if (encode_secret_file_data(encInfo) == e_failure)
        return e_failure;

    if (copy_remaining_img_data(encInfo->fptr_src_image,
                                encInfo->fptr_stego_image) == e_failure)
        return e_failure;

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;
}

/* Check operation type */
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
        return e_encode;

    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;

    return e_unsupported;
}

/* Read and validate arguments */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    encInfo->src_image_fname = argv[2];
    encInfo->secret_fname = argv[3];

    if (strstr(argv[2], ".bmp") == NULL)
    {
        return e_failure;
    }

    char *dot = strrchr(argv[3], '.');

    if (dot == NULL)
    {
        return e_failure;
    }

    if (strlen(dot + 1) >= MAX_FILE_SUFFIX)
    {
        return e_failure;
    }

    strcpy(encInfo->extn_secret_file, dot + 1);

    if (argv[4] != NULL)
    {
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego_img.bmp";
    }

    return e_success;
}
