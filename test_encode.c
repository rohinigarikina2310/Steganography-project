#include <stdio.h>
#include "common.h"
#include "encode.h"
#include "types.h"
#include "decode.h"


int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    if (argc < 3)
    {
        printf("Invalid arguments\n");
        return 1;
    }

    OperationType op_type = check_operation_type(argv);

    if (op_type == e_encode)
    {
        if (argc < 4)
        {
            printf("Invalid encoding arguments\n");
            return 1;
        }

        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            if (do_encoding(&encInfo) == e_success)
            {
                printf("Encoding successful\n");
            }
            else
            {
                printf("Encoding failed\n");
            }
        }
    }
    else if (op_type == e_decode)
    {
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if (do_decoding(&decInfo) == e_success)
            {
                printf("Decoding successful\n");
            }
            else
            {
                printf("Decoding failed\n");
            }
        }
    }
    else
    {
        printf("Unsupported operation\n");
        return 1;
    }

    return 0;
}
