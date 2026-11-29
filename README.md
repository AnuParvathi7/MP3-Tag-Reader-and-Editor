# MP3 Tag Reader & Editor

A simple command-line tool written in C to read and edit metadata in MP3 files.

## About

I built this project to get a better understanding of file handling in C and how metadata is stored inside MP3 files.

The program allows you to view the existing tags of an MP3 file and edit selected information such as the title, artist, album, year, genre, and comment. While working on it, I got to deal with the actual bytes stored in a file instead of just working with normal text or data.

## Features

- View metadata from an MP3 file
- Edit selected tags
- Supports title, artist, album, year, genre, and comment
- Command-line interface
- Help option to display usage information
- Handles ID3 tag data and endianness conversion

## Technologies Used

- C
- GCC
- Linux
- File handling
- Structures and pointers

## How to Compile

Compile the project using GCC:

```bash
gcc main.c view.c edit.c help.c endianess_conversion.c -o mp3_tag_reader
```

## Usage

### View MP3 Information

To view the metadata of an MP3 file:

```bash
./a.out -v file_name
```

Example:

```bash
./a.out -v sample.mp3
```

### Edit MP3 Information

To edit a tag, use:

```bash
./a.out -e file_name choice "new_value"
```

The available options are:

| Option  |  Tag  |
|---------|-------|
|  `-t`   | Title |
|  `-a`   | Artist|
|  `-y`   | Year  |
|  `-A`   | Album |
|  `-g`   | Genre |
|  `-c`   |Comment|

Example — changing the song title:

```bash
./a.out -e sample.mp3 -t "New Song Title"
```

Example — changing the artist:

```bash
./a.out -e sample.mp3 -a "New Artist"
```

### Help

To see the available commands and editing options:

```bash
./a.out --h
```

## What I Learned

This project helped me understand file handling in C much better. I worked with file positioning, reading and writing data, structures, pointers, command-line arguments, and byte-level operations.

I also learned about ID3 tags and endianness, and spent time debugging issues that came up while reading and modifying file data. It was a good experience in understanding how a program works with a file internally, beyond just opening and closing it.