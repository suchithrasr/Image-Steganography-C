#ifndef ENCODE_H
#define ENCODE_H

#include "types.h"   // Contains user-defined data types
#include <stdio.h>
/*
 * Constants used during encoding
 */

/* Number of secret bytes processed at a time */
#define MAX_SECRET_BUF_SIZE 1

/* Number of image bytes required to store one secret byte */
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)

/* Maximum size supported for file extension */
#define MAX_FILE_SUFFIX 4

/*
 * Structure used to store all information
 * required during the encoding process.
 */
typedef struct _EncodeInfo
{
    /* Source Image Information */

    // Name of source BMP image
    char *src_image_fname;

    // File pointer to source image
    FILE *fptr_src_image;

    // Maximum data that can be hidden in image
    uint image_capacity;

    // Bits per pixel (typically 24 for BMP)
    uint bits_per_pixel;

    // Temporary buffer for image data
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Information */

    // Name of secret file to be hidden
    char *secret_fname;

    // File pointer to secret file
    FILE *fptr_secret;

    // Stores secret file extension
    char extn_secret_file[MAX_FILE_SUFFIX];

    // Temporary buffer for secret data
    char secret_data[MAX_SECRET_BUF_SIZE];

    // Size of secret file in bytes
    long size_secret_file;

    /* Stego Image Information */

    // Name of output stego image
    char *stego_image_fname;

    // File pointer to stego image
    FILE *fptr_stego_image;

} EncodeInfo;


/*-------------------------------------------------------
 * Function Prototypes
 *------------------------------------------------------*/

/* Determine operation type (Encode/Decode) */
OperationType check_operation_type(char *argv[]);

/* Validate encoding command-line arguments */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);

/* Execute complete encoding process */
Status do_encoding(EncodeInfo *encInfo);

/* Open source image, secret file and stego image */
Status open_files(EncodeInfo *encInfo);

/* Verify image has enough capacity */
Status check_capacity(EncodeInfo *encInfo);

/* Calculate BMP image capacity */
uint get_image_size_for_bmp(FILE *fptr_image);

/* Determine file size in bytes */
uint get_file_size(FILE *fptr);

/* Copy 54-byte BMP header */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image);

/* Encode magic string into image */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo);

/* Encode secret file extension size */
Status encode_secret_file_extn_size(long extn_size, EncodeInfo *encInfo);

/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo);

/* Encode actual secret file content */
Status encode_secret_file_data(EncodeInfo *encInfo);

/* Encode data into image using LSB technique */
Status encode_data_to_image(char *data, int size,
                            FILE *fptr_src_image,
                            FILE *fptr_stego_image);

/* Embed one byte into 8 image bytes */
Status encode_byte_to_lsb(char data, char *image_buffer);

/* Copy remaining image data unchanged */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif