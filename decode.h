#ifndef DECODE_H
#define DECODE_H

#include "types.h"   // Contains user-defined data types

/*
 * Maximum size supported for file extension.
 * Examples:
 * .txt
 * .c
 * .sh
 */
#define MAX_FILE_SUFFIX 4

/*
 * Structure used to store all information
 * required during the decoding process.
 */
typedef struct _DecodeInfo
{
    /* Stego Image Information */

    // Name of the stego BMP image containing hidden data
    char *stego_image_fname;

    // File pointer to stego image
    FILE *fptr_stego_image;

    /* Output File Information */

    // Name of output file used to store extracted data
    char *output_file_fname;

    // File pointer to output file
    FILE *fptr_output_file;

    // Stores decoded file extension (.txt, .c, etc.)
    char extn_secret_file[MAX_FILE_SUFFIX];

    // Size of decoded file extension
    int extn_size;

    // Size of hidden file in bytes
    int size_secret_file;

} DecodeInfo;

/*-------------------------------------------------------
 * Function Prototypes
 *------------------------------------------------------*/

/* Determine whether operation is encode or decode */
OperationType check_operation_type(char *argv[]);

/* Validate command line arguments for decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Execute complete decoding process */
Status do_decoding(DecodeInfo *decInfo);

/* Open stego image and output file */
Status open_files_decode(DecodeInfo *decInfo);

/* Decode and verify magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode size of secret file extension */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode size of hidden file */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode hidden file content */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode data from image using LSB technique */
Status decode_data_from_image(char *data, int size,
                              FILE *fptr_stego_image);

/* Reconstruct one character from 8 LSB bits */
char decode_byte_from_lsb(char *image_buffer);

/* Reconstruct integer value from 32 LSB bits */
int decode_size_from_lsb(char *image_buffer);

#endif