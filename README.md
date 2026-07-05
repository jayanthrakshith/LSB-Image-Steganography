# LSB Image Steganography

## Overview

This project implements Image Steganography using the Least Significant Bit (LSB) algorithm in C. It allows users to securely hide secret text inside BMP image files and later extract the hidden message without visibly altering the image.

The project demonstrates file handling, bit manipulation, image processing concepts, and modular programming in C.

---

## Features

- Hide secret messages inside BMP images
- Extract hidden messages from encoded images
- Uses Least Significant Bit (LSB) encoding
- Supports BMP image format
- Efficient bit-level manipulation
- Modular C implementation

---

## Technologies Used

- C Programming
- File Handling
- Bit Manipulation
- BMP Image Processing
- Linux

---

## Project Structure

```
.
├── main1.c
├── encode1.c
├── decode.c
├── encode1.h
├── decode.h
├── common.h
├── types.h
├── beautiful.bmp
├── stego.bmp
└── secret.txt
```

---

## How it Works

### Encoding

- Read the source BMP image.
- Read the secret text file.
- Embed each secret bit into the Least Significant Bit of every image byte.
- Generate the encoded image.

### Decoding

- Read the encoded BMP image.
- Extract LSB bits.
- Reconstruct the original secret message.

---

## Learning Outcomes

- File I/O in C
- Bitwise operations
- Binary file manipulation
- Modular programming
- Image steganography fundamentals

---

## Author

**Jayanth Rakshith**
