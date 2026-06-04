/*
 * encode.c
 * ------------------------------------------------
 * Implements LSB (Least Significant Bit) based
 * image steganography encoding.
 *
 * Responsibilities:
 * - Open required files
 * - Validate input arguments
 * - Check image capacity
 * - Hide secret file information
 * - Generate stego image
 */

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "common.h"
#include "types.h"

/*
 * Calculates BMP image capacity.
 *
 * Width  -> Stored at offset 18
 * Height -> Stored at offset 22
 *
 * Capacity = Width × Height × 3
 * (3 bytes per pixel for 24-bit BMP)
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/*
 * Opens source image, secret file
 * and destination stego image.
 *
 * Returns:
 * e_success -> All files opened
 * e_failure -> File opening failed
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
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

/*
 * Validates command line arguments.
 *
 * Checks:
 * - Source image is BMP
 * - Secret file exists with extension
 * - Stego image name is provided
 *   or default name is assigned
 */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    encInfo->src_image_fname = argv[2];
    encInfo->secret_fname = argv[3];
    if (argv[4] != NULL)
        encInfo->stego_image_fname = argv[4];
    else
        encInfo->stego_image_fname = "stego_img.bmp";

    if (strstr(encInfo->src_image_fname, ".bmp") == NULL)
        return e_failure;

    char *extn = strchr(encInfo->secret_fname, '.');
    if (extn == NULL)
        return e_failure;
    strcpy(encInfo->extn_secret_file, extn);

    return e_success;
}

/*
 * Determines size of a file in bytes.
 *
 * Uses:
 * fseek() to move to end of file
 * ftell() to obtain current position
 */
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    fseek(fptr, 0, SEEK_SET);
    return size;
}

/*
 * Verifies whether image has enough
 * capacity to store secret data.
 *
 * Data stored:
 * - Magic string
 * - Extension size
 * - Extension
 * - Secret file size
 * - Secret file data
 */
Status check_capacity(EncodeInfo *encInfo)
{
    /* Calculate total bytes required for encoding */
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    uint total_bytes_needed = (2 + 4 + strlen(encInfo->extn_secret_file) + 4 + encInfo->size_secret_file) * 8;
    if (encInfo->image_capacity > total_bytes_needed)
        return e_success;
    else
        return e_failure;
}

/*
 * Copies first 54 bytes of BMP file.
 *
 * Header must remain unchanged to
 * preserve image format integrity.
 */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];        // a buffer
    rewind(fptr_src_image); // moves the file pointer of the source image back to the beginning(0 bytes).
    fread(header, 54, 1, fptr_src_image);
    fwrite(header, 54, 1, fptr_dest_image);
    return e_success;
}

/*
 * Encodes one character into
 * 8 image bytes using LSB technique.
 *
 * 1 character = 8 bits
 * 8 image bytes = 8 LSB locations
 */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        /* Replace image byte LSB with data bit */
        // image_buffer[i] &=0xFE;//clear LSB 0xFE =(~1)
        // image_buffer[i]=image_buffer[i]|((data>>(7-i))&1);//set bit/another method
        image_buffer[i] = (image_buffer[i] & ~1) | ((data & (1 << (7 - i))) >> (7 - i));
    }
    return e_success;
}

/*
 * Encodes a 32-bit integer value
 * into 32 image bytes.
 *
 * Used for:
 * - Extension size
 * - Secret file size
 */
Status encode_size_to_lsb(int data, char *image_buffer)
{
    for (int i = 0; i < 32; i++)
    {
        image_buffer[i] = (image_buffer[i] & ~1) | ((data & (1 << (31 - i))) >> (31 - i));
    }
    return e_success;
}

/*
 * Encodes a string or file data
 * into image pixels using LSB encoding.
 */
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for (int i = 0; i < size; i++)
    {
        /* Read 8 image bytes and embed one character */
        fread(image_buffer, 8, 1, fptr_src_image);
        encode_byte_to_lsb(data[i], image_buffer);
        fwrite(image_buffer, 8, 1, fptr_stego_image);
    }
    return e_success;
}

/*
 * Encodes predefined magic string.
 *
 * Used during decoding to verify
 * that image contains valid hidden data.
 */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_data_to_image((char *)magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

/*
 * Encodes size of secret file extension.
 *
 * Example:
 * ".txt" -> size = 4
 */
Status encode_secret_extn_size(long extn_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, encInfo->fptr_src_image);
    encode_size_to_lsb(extn_size, buffer);
    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

/*
 * Encodes secret file extension.
 *
 * Examples:
 * .txt
 * .c
 * .pdf
 */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    encode_data_to_image((char *)file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

/*
 * Encodes secret file size.
 *
 * Decoder uses this information
 * to determine extraction length.
 */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char Buffer[32];
    fread(Buffer, 32, 1, encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, Buffer);
    fwrite(Buffer, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

/*
 * Encodes actual secret file content
 * into image pixels.
 */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[encInfo->size_secret_file]; // it will store the size of charcater buffer size (here wwe cant fix the size because it may vary based on .c files)
    rewind(encInfo->fptr_secret);
    /* Read complete secret file into buffer */
    fread(buffer, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    encode_data_to_image(buffer, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

/*
 * Copies remaining image data after
 * encoded region without modification.
 */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;
    while (fread(&buffer, 1, 1, fptr_src))
        fwrite(&buffer, 1, 1, fptr_dest);

    return e_success;
}

/*
 * Controls complete encoding workflow.
 *
 * Steps:
 * 1. Open files
 * 2. Check image capacity
 * 3. Copy BMP header
 * 4. Encode magic string
 * 5. Encode extension size
 * 6. Encode extension
 * 7. Encode secret file size
 * 8. Encode secret file data
 * 9. Copy remaining image data
 */
Status do_encoding(EncodeInfo *encInfo)
{
    /* Step 1: Open files */
    if (open_files(encInfo) != e_success)
    {
        printf("Error: Opening files failed\n");
        return e_failure;
    }

    /* Step 2: Check capacity */
    if (check_capacity(encInfo) != e_success)
    {
        printf("Error: Image does not have enough capacity\n");
        return e_failure;
    }

    /* Step 3: Copy BMP header */
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("Error: Copying BMP header failed\n");
        return e_failure;
    }

    /* Step 4: Encode magic string */
    if (encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        printf("Error: Encoding magic string failed\n");
        return e_failure;
    }

    /* Step 5: Encode secret extension size */
    if (encode_secret_extn_size(strlen(encInfo->extn_secret_file), encInfo) != e_success)
    {
        printf("Error: Encoding extension size failed\n");
        return e_failure;
    }

    /* Step 6: Encode secret file extension */
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
    {
        printf("Error: Encoding file extension failed\n");
        return e_failure;
    }

    /* Step 7: Encode secret file size */
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        printf("Error: Encoding secret file size failed\n");
        return e_failure;
    }

    /* Step 8: Encode secret file data */
    if (encode_secret_file_data(encInfo) != e_success)
    {
        printf("Error: Encoding secret file data failed\n");
        return e_failure;
    }

    /* Step 9: Copy remaining image data */
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("Error: Copying remaining image data failed\n");
        return e_failure;
    }

    return e_success; // All good
}
