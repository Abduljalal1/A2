/* main.c
 * 
 * Author: <TODO: your name here>
 * Lab instructor: <TODO: Your lab instructor's name here>
 * Lecture instructor: <TODO: Your lecture instructor's name here>
 */

#include <stdio.h>
#include <string.h>
#include "sharedInv.h"
#include "packInv.h"

int main(int argc, char *argv[]){


int main(int argc, char *argv[]){
        int i = 0;
        int j = 0;
        char ext[3];
        while (argv[2][i] != '.'){
                //printf("%c\n", argv[2][i]);
                i ++;
                }
                i++;
                while (argv[2][i] != '\0'){
                //      printf("%c", argv[2][i]);
                        ext[j] = argv[2][i];
                        i ++;
                        j ++;
        }
        ext [j] = '\0';
//      printf("%s\n", ext);

        //printf("Main: %s\n", argv[2]);
        if (strcmp(ext, "log") == 0){
//              printf("<SUCCESS>");
                packInventory(argc, argv);
        }

//         if (strcmp(ext, "bin") == 0){
//              printf("<SUCCESS>");
//                readInventory(argc, argv);
//        }

        return 0;
}

}
