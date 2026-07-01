# MP3 Tag Reader & Editor

## Overview
This project is a Command-Line MP3 Tag Reader and Editor developed in C. It enables users to read and modify ID3v2 metadata stored in MP3 files without affecting the audio content. The project demonstrates concepts such as binary file handling, structures, command-line argument processing, dynamic memory allocation, and endian conversion.

## Features
- View MP3 metadata
- Edit Title
- Edit Artist
- Edit Album
- Edit Year
- Edit Genre
- Edit Comment
- Preserves original audio data while updating metadata
- Command-line interface
- Binary file manipulation

## Technologies Used
- C Programming
- GCC Compiler
- File Handling
- Dynamic Memory Allocation
- Structures
- Command-Line Arguments

## Project Structure
- main.c – Handles command-line arguments and program flow
- type.c – Reads MP3 ID3 tags and utility functions
- edit.c – Edits selected MP3 metadata
- type.h – Structure and function declarations

## Learning Outcomes
- Binary File Handling
- ID3 Tag Processing
- Endian Conversion
- Memory Management
- Modular Programming in C

## Future Enhancements
- Support for album artwork
- Batch editing multiple MP3 files
- UTF-8 tag support
- Interactive menu-based interface