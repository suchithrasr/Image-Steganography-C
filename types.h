#ifndef TYPES_H
#define TYPES_H

/*
 * types.h
 * --------------------------------------
 * Contains user-defined data types used
 * throughout the steganography project.
 */

/* Alias for unsigned int */
typedef unsigned int uint;

/*
 * Status values returned by functions.
 *
 * e_success : Operation completed successfully
 * e_failure : Operation failed
 */
typedef enum
{
    e_success,
    e_failure
} Status;

/*
 * Supported operation types.
 *
 * e_encode      : Perform encoding
 * e_decode      : Perform decoding
 * e_unsupported : Invalid operation
 */
typedef enum
{
    e_encode,
    e_decode,
    e_unsupported
} OperationType;

#endif