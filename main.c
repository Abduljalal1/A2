/* main.c
 *
 * Author: Abduljalal Akhtar, Moshen Abbasi
 * ID: 3174231, 3154923
 * Lab instructor: Hanan S.
 * Lecture instructor: Hanan S.
 */

#include <stdio.h>
#include <string.h>
#include "sharedInv.h"
#include "packInv.h"
int main(int argc, char *argv[]){
	int i = 0;
	int j = 0;
	int a = 0;
	char ext[4];

	while (i < argc){

		if(strcmp(argv[i], "-i") == 0){
			while (argv[i + 1][j] != '.'){
				j++;
			}
			j ++;
			while (argv[i + 1][j] != '\0'){
				ext[a] = argv[i + 1][j];
				a++;
				j++;
			}

			ext [a] = '\0';
			}
	i ++;
	}


//	packInventory(argc, argv);
	if (strcmp(ext, "log") == 0){
		packInventory(argc, argv);
	}

	else if (strcmp(ext, "bin") == 0){
                readInventory(argc, argv);
        }

	else{
		usage();
		return 1;
	}

	return 0;
}
