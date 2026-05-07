/*
 * fsdel.c
 * 
 * Copyright 2025 chyu123 <chyu123@gmail.com>
 * 
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
 * MA 02110-1301, USA.
 * 
 * 
 */


 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <time.h>
 #include <windows.h>
 #include <wincrypt.h>
 #include <string.h>
 
 #define MB (1024 * 1024)
 
 // Function to display the progress bar
 void displayProgress(size_t completed, size_t total) {
     int barWidth = 50;
     float progress = (float)completed / total;
     int position = barWidth * progress;
 
     printf("[");
     for (int i = 0; i < barWidth; i++) {
         if (i < position) printf("=");
         else if (i == position) printf(">");
         else printf(" ");
     }
     printf("] %.2f%%\r", progress * 100);
     fflush(stdout);
 }
 
 // Overwriting function with progress bar
 void overwrite(FILE *file, size_t size, int pass) {
     fseek(file, 0, SEEK_SET);
     unsigned char buffer[MB];
     size_t written = 0;
 
     printf("\nPass %d in progress...\n", pass);
 
     while (written < size) {
         size_t toWrite = (size - written) > MB ? MB : (size - written);
         if (pass == 1) {
             memset(buffer, 0, toWrite); // Fill with zeros
         } else if (pass == 2) {
             memset(buffer, 0xFF, toWrite); // Fill with ones
         } else {
             for (size_t i = 0; i < toWrite; i++) buffer[i] = rand() % 256; // Fill with random data
         }
 
         fwrite(buffer, 1, toWrite, file);
         fflush(file);
         written += toWrite;
 
         displayProgress(written, size); // Update progress bar
     }
 
     printf("\nPass %d completed.\n", pass);
 }
 
 void obscureFilename(const char *original, char *newNameOut, size_t maxlen) {
     snprintf(newNameOut, maxlen, "%s.deleted.%lu", original, GetTickCount());
     MoveFileA(original, newNameOut);
 }
 
 void secureDelete(const char *filename) {
     
     char newName[MAX_PATH];
     obscureFilename(filename, newName, MAX_PATH);
     filename = newName;
     FILE *file = fopen(filename, "r+b");
     if (!file) {
         perror("Error opening file");
         return;
     }
     fseek(file, 0, SEEK_END);
     size_t fileSize = ftell(file);
     rewind(file);
 
     printf("\nFile size: %.2f MB\n", (float)fileSize / MB);
 
     srand((unsigned int)time(NULL));
 
     if (fileSize <= 50 * MB) {
         printf("\nPerforming full secure deletion...\n");
         for (int pass = 1; pass <= 3; pass++) overwrite(file, fileSize, pass);
     } else {
         printf("\nPerforming partial secure deletion for large file...\n");
         size_t firstBlockSize = fileSize / 10;
         printf("\nSecurely deleting first block (10%%)...\n");
         for (int pass = 1; pass <= 3; pass++) overwrite(file, firstBlockSize, pass);
 
         size_t randomSize = fileSize / 50; // 2% of file size
         for (int i = 0; i < 5; i++) {
             size_t position = rand() % (fileSize - randomSize);
             fseek(file, position, SEEK_SET);
             printf("\nSecurely deleting at random position %d...\n", i + 1);
             for (int pass = 1; pass <= 3; pass++) overwrite(file, randomSize, pass);
         }
     }
 
     fclose(file);
     DeleteFileA(newName);
     //remove(filename); // Delete the file after overwriting
     printf("\nSecure deletion completed for %s\n", filename);
 }
 
 int main(int argc, char *argv[]) {
     if (argc != 2) {
         printf("Usage: %s <filename>\n", argv[0]);
         return 1;
     }
     secureDelete(argv[1]);
     return 0;
 }
 