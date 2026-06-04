/*
 * common.h
 * ------------------------------------
 * Contains common macros and definitions
 * shared across encoding and decoding
 * modules of the Steganography project.
 */

#ifndef COMMON_H
#define COMMON_H

/* 
 * Magic string used to verify whether
 * the image contains hidden data.
 * During encoding, this string is embedded
 * into the image and checked during decoding.
 */
#define MAGIC_STRING "#*"

#endif