# Image Steganography-project

# Project Description
Image Steganography is a C-based project that allows users to hide secret messages inside BMP images and retrieve the hidden messages through decoding.
The project demonstrates how data can be securely hidden inside an image using C programming concepts.

# Features
1. Encode secret messages into BMP images.
2. Decode hidden messages from encode images.
3. Supports text file handling.
4. uses bitwise operations for data encoding and decoding.
5. Uses modular programming with separate source and header files.

# Technologies Used
1. C programming
2. File handling
3. Bitwise Operations
4. Data Structures
5. BMP image Processing

# Project Files
1. encode.c - Encoding functionality.
2. decode.c - Decoding functionality.
3. common.h - Common definitions.
4. encode.h - Encoding declarations.
5. decode.h - Decoding declarations.
6. types.h - Type definitions.

# How to Compile and Run
Prerequisites
1. GCC compiler
2. C Programming environment
- compilation :
 gcc test_encode.c encode.c decode.c -o steganography
- encoding :
./steganography -e beautiful.bmp secret.txt
- decoding :
./steganography -d stego.bmp


## How it Works
1.Select a BMP image.
2.Provide the secret text file.
3.Encode the secret message into the image.
4.Decode the image to retrieve the hidden message.

## Applications
1.Data hiding
2.Information Security
3.Secure message sharing



# Author
Rohini Garikina.


