# PlagiaX

A beginner C++ console plagiarism detector. It compares text files by matching words and three-word phrases.

## Features
- Compare two files, or rank up to 10 reference files against one
- Word and phrase similarity scores with a LOW / MEDIUM / HIGH verdict
- Comparison history saved to `history.txt`

## Build and run
```
g++ PlagiaX.cpp -o PlagiaX
./PlagiaX
```
On Windows, run `PlagiaX.exe`.

## Try it
Choose option 1, then enter `suspect.txt` as the file to check and `original.txt` as the reference.
