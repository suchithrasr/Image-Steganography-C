/*
 * main.c
 * ------------------------------------------------
 * Entry point of the Image Steganography Project.
 *
 * Supports:
 * 1. Encoding secret data into BMP image
 * 2. Decoding secret data from BMP image
 *
 * Operation is selected using command-line
 * arguments (-e for encode, -d for decode).
 */

#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"

/*
 * Main function
 *
 * Workflow:
 * 1. Validate command-line arguments
 * 2. Identify operation type
 * 3. Perform encoding or decoding
 * 4. Display status messages
 */
int main(int argc, char *argv[])
{
    /* Structure used for encoding operation */
    EncodeInfo encInfo;

    /* Structure used for decoding operation */
    DecodeInfo decInfo;

    /* Check minimum required command-line arguments */
    if (argc < 3)
    {
        printf("Error: Insufficient arguments\n");
        printf("Usage:\n");
        printf("For Encoding: ./a.out -e <.bmp> <.txt> [output.bmp]\n");
        printf("For Decoding: ./a.out -d <stego.bmp> [output.txt]\n");
        return 1;
    }

    /* Determine whether user selected encoding or decoding */
    int res = check_operation_type(argv);

    if (res == e_encode)
    {
        /* Execute encoding operation */
        printf("Selected encoding operation\n");

        /* Validate encoding arguments */
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("Validation Successful. Starting encoding...\n");

            /* Start encoding process */
            if (do_encoding(&encInfo) == e_success)
            {
                printf("Encoding Completed Successfully\n");
            }
            else
            {
                printf("Error: Encoding Failed\n");
                return 1;
            }
        }
        else
        {
            printf("Error: Invalid arguments for encoding\n");
            return 1;
        }
    }
    else if (res == e_decode)
    {
        /* Execute decoding operation */
        printf("Selected decoding operation\n");

        /*Validate decoding arguments */
            if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("Validation Successful. Starting decoding...\n");

            /* Start decoding process */
            if (do_decoding(&decInfo) == e_success)
            {
                printf("Decoded file successfully!\n");
            }
            else
            {
                printf("Error: Decoding failed.\n");
                return 1;
            }
        }
        /* Invalid operation selected */
        else
        {
            printf("Error: Invalid arguments for decoding\n");
            return 1;
        }
    }
    else
    {
        printf("Error: Unsupported operation. Use -e or -d.\n");
        return 1;
    }

    return 0;
}

/*
 * Determines requested operation type.
 *
 * Input:
 * argv[1]
 *
 * "-e" -> Encoding
 * "-d" -> Decoding
 *
 * Returns:
 * e_encode
 * e_decode
 * e_unsupported
 */
OperationType check_operation_type(char *argv[])
{
    /* User selected encoding */
    if (strcmp(argv[1], "-e") == 0)
        return e_encode;
    /* User selected decoding */
    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;
    /* Invalid operation option */
    else
        return e_unsupported;
}
