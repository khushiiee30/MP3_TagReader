## 🎵 MP3 Tag Reader & Editor in C

A menu-driven MP3 Tag Reader & Editor developed in C that allows users to view and modify ID3v2 metadata stored in MP3 audio files. The application supports displaying and editing essential tags such as Title, Artist, Album, Year, Content Type, and Comments while preserving the integrity of the audio file using binary file handling.

This project demonstrates the practical implementation of file handling, structures, pointers, dynamic memory allocation, command-line arguments, modular programming, and binary file manipulation in C.


## 🚀 Features

🎵 View MP3 Metadata

✏️ Edit MP3 Tags

📄 Display Title, Artist, Album, Year, Content & Comment

📝 Update Individual ID3v2 Tags

✅ Command-Line Argument Validation

🔄 Big-Endian to Little-Endian Conversion

📂 Binary File Handling

🛡️ Safe Editing Using Temporary File Replacement

🧩 Modular Program Design



## 🛠️ Technologies Used

-> C Programming

-> Structures

-> Pointers

-> Dynamic Memory Allocation

-> Binary File Handling

-> String Handling (string.h)

-> Command-Line Arguments

-> Modular Programming

-> ID3v2 MP3 Metadata


## 📂 Project Structure

MP3_Tag_Reader/
│── mp3_main.c         # Program entry point
│── mp3_view.c         # View MP3 metadata
│── mp3_edit.c         # Edit MP3 metadata
│── functions.c        # Validation and utility functions
│── mp3_header.h       # Structure definitions & function declarations
│── sample.mp3         # Sample MP3 file
│── README.md          # Project documentation
│── LICENSE            # License information


## ⚙️ Functional Modules

View Tags – Reads and displays MP3 metadata stored in ID3v2 frames.

Edit Tags – Updates selected metadata fields without affecting audio data.

Command-Line Validation – Validates user input and supported edit options.

Endian Conversion – Converts frame sizes for accurate binary processing.

File Handling – Reads, writes, and updates MP3 files safely using a temporary file.

Tag Mapping – Maps user options (-t, -a, -A, -y, -m, -c) to corresponding ID3v2 frame identifiers.


## ▶️ How to Compile and Run

Compile

gcc mp3_main.c mp3_view.c mp3_edit.c functions.c -o mp3tag


View MP3 Metadata

./mp3tag -v sample.mp3


Edit MP3 Metadata

Edit Title

./mp3tag -e -t "New Song Title" sample.mp3

Edit Artist

./mp3tag -e -a "Artist Name" sample.mp3

Edit Album

./mp3tag -e -A "Album Name" sample.mp3

Edit Year

./mp3tag -e -y "2025" sample.mp3

Edit Comment

./mp3tag -e -c "My Favourite Song" sample.mp3


## 📸 Supported Operations

========== MP3 TAG READER & EDITOR ==========

1. View MP3 Metadata
2. Edit Title
3. Edit Artist
4. Edit Album
5. Edit Year
6. Edit Content Type
7. Edit Comment

=============================================


## 📖 Concepts Implemented

-> Structures

-> Pointers

-> Functions

-> Modular Programming

-> Binary File Handling

-> Dynamic Memory Allocation

-> Command-Line Argument Processing

-> String Manipulation

-> Endian Conversion

-> ID3v2 Frame Processing


## 🎯 Learning Outcomes

Through this project, I gained practical experience in:

Parsing and manipulating binary file formats

Reading and modifying ID3v2 metadata frames

Designing a modular C application

Working with pointers and dynamic memory

Implementing file handling using binary streams

Processing command-line arguments

Applying endian conversion techniques

Improving debugging and problem-solving skills


## 🔮 Future Enhancements

🎨 Graphical User Interface (GUI)

🖼️ Album Artwork Viewer & Editor

📑 Batch Editing Multiple MP3 Files

🌍 Unicode (UTF-16/UTF-8) Tag Support

🎼 Playlist Management

📊 MP3 Metadata Export to CSV/JSON

☁️ Cloud Backup for Metadata


## 👨‍💻 Author

## ** Khushi Kumari**



