### FSDEL - Fast and Secure (enough) Delete

------------
The fsdel program is a command-line utility developed in C programming language that uses Windows APIs for its operations, such as file handling (reading/writing). It's designed primarily around the goal of deleting large encrypted files at high speed while ensuring recovery. This can be useful when dealing with sensitive data or applications where deletion should not cause immediate loss of critical information due to overwrite issues and performance is a key concern in these cases, such as file encryption software like fsdel itself (the larger version).

#### Here's how the program works:
1. It first prompts for user input through command line arguments which are assumed to be filenames of files on execution from where it has been called after compiling and running in a Windows environment using MinGW or similar compiler tools (compiled with GCC). The filename is then passed into the secureDelete function.
2. Inside this, firstly we display file size to be deleted: 50MB for full deletion method & random positions of data set length at a rate of two-thirds ie one third over original filesize in each pass (for partial delete). The rest passes are used as per the requirement mentioned.
3. If less than or equal to half million bytes, it performs an entire file erasure; if greater then 5MB sets can be deleted at random locations while using a rate of two-thirds from full filesize in each pass (for partial delete). This method is repeated three times for total completion and deletion.
4. After performing all these operations the utility will obscure original file names with 'deleted.' suffix, then remove it after successful secure erasure to prevent accidental removal of sensitive data or corruption due to overwrites/partially written files etc., which can be removed by removing DeleteFileA(newName).
5. It's important note that you must have permission in your system for the deletion and execution, as Windows security restrictions may block such actions (for example: file access denied error). Finally it uses windows APIs to carry out these operations making sure code is platform independent while ensuring full functionality on all platforms using MinGW or similar compilers.

#### compile and run

To compile the fsdel source file, you'll need a C compiler that supports GCC (like gcc-mingw32 on Windows). Once it is compiled successfully, proceed with running this application.

Here are some steps assuming your current directory contains both .c and .h files: fsdel.c main.c. You can compile these into an executable using the following commands in a terminal or command prompt (assuming you're on Windows):

```c++
gcc -o outputfile fsdel.c
```
After the compilation succeeds you can run this program from command line by executing following commands in terminal or cmd prompt : In Windows use outputfile as argument, if it is .exe file then no additional arguments needed else pass filename on which fsdel will be applied. 

For example: `fsdel "filename"` where **'filename'** should replace with your target text files name and extension e.g., test_largeFile for large File data set size of 50MB