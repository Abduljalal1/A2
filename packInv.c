/* packInv.c
 *
 * Author: <TODO: Abduljalal Akhtar>
 * Lab instructor: <TODO: Hanan S.>
 * Lecture instructor: <TODO: Hanan S.>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>
#include "sharedInv.h"
#include "packInv.h"

struct Node *first;
unsigned short count = 0;
unsigned int col = 0;

// collapsing
// sorting
// big-endian order
// -s, -c flags

// sprintf();
Record *arrCollapsed(Record *arr){
		Record *arrC = (Record*) malloc((count) * sizeof(Record)); 
		int i = 1, j =0;
		int collapse = 1;
		//arr[0];
		while (i < count){

//			if (strcmp(arr[i].event, "OUT") == 0){
			if ((arr[i-1].event == arr[i].event) && (arr[i-1].quantity == arr[i].quantity)
				 && ((strcmp(arr[i-1].sku, arr[i].sku)) == 0)
				 && ((strcmp(arr[i-1].note, arr[i].note)) == 0) && (collapse < 256)){
//				printf("<?>\n");
				collapse ++;
				i ++;
//				j++;
//				arr[j] = arr[i];
//				arrC[i].event = arr[i].event;
//				arrC[i].event = arrC[i].event | 8;
//				arrC[i].quantity = arr[i].quantity;
//				arrC[i].sku = malloc(strlen(arr[i].sku) + 1);

//				strcpy(arrC[i].sku, arr[i].sku);
//				arrC[i].note = malloc(strlen(arr[i].note));
//				char *new_note = (char*) malloc(sizeof(char) * (strlen(arr[i].note) +2));
//                                sprintf(new_note,"%d%s",collapse, arr[i].note);
//				arrC[i].note = malloc(strlen(new_note) + 1);
//                                strcpy(arrC[i].note, new_note);


				//strcpy(arrC[i].note, arr[i].note);
				//char *new_note = (char*) malloc(sizeof(char) * (strlen(arr[i].note) +2));
                                //sprintf(new_note,"%d%s",collapse, arr[i].note);
                                //strcpy(arrC[i].note, new_note);

//				collapse ++;
//				printf("<%d><%d><%s><%s>  %d    %d\n", arrC[i].event, arrC[i].quantity, arrC[i].sku, arrC[i].note, collapse, j);
				//arrC[i].event = arr[i].event;
//				//printf("%d\n", arrC[i].event);
//				j++;
//				collapse ++;
//				j ++;
				}
			else{

				printf("%d\n\n", i);
				arrC[j].timestamp = arr[i - 1].timestamp;
				arrC[j].event = arr[i].event;
				//arrC[j].event = arr[i].event|8;
				arrC[j].quantity = arr[i].quantity;
				arrC[j].sku = malloc(strlen(arr[i].sku) + 1);
				strcpy(arrC[j].sku, arr[i].sku);
				if (collapse > 1){
				arrC[j].event = arrC[j].event | 8;
				char *new_note = (char*) malloc(sizeof(char) * (strlen(arr[i].note) +2 ));
				sprintf(new_note,"%d%s",collapse, arr[i].note);
				arrC[j].note = malloc(strlen(new_note) + 1);
				strcpy(arrC[j].note, new_note);
				}
				else{

				arrC[j].note = malloc(strlen(arr[i].note) + 1);
                                strcpy(arrC[j].note, arr[i].note);
				}
//				printf("%s\n", arrC[j].note);
				printf("<%d><%d><%s><%s>  %d    %d\n", arrC[j].event, arrC[j].quantity, arrC[j].sku, arrC[j].note, collapse, j);
				collapse = 1;
				i++;
				j++;

//				arr[j] = arr[i];
			//	j = i + 1;
			//	if (j == count)
			//		break;
			}
//		arr->count = collapse;
//		printf("Num: %d\n", collapse);
//		i++;
		col = j;
		}
		
//	printf("%s\n", arrC[i].note);
	printf("Num: %d\n", collapse);
	return arrC;
}

//void cNote(char count, char n1[], char n2[]){
		//n2 = malloc(strlen(n1) + 1);
//		int i = 0;
		//strcpy(&n2[i],&count);
//		n2[0] = count;
//		while (strcmp(n1, '\0') != 0){
//		while (n1[i] != '\0'){
//			n2[i+1] = n1[i];
//			i ++;
//		}
//		n2[i+1] = '\0';
//		printf("%s\n", n2);
//}


void writeCollapse(char *output, Record *arr, int c){
//	char n1;
         int len;
         unsigned char v = 1;
         unsigned char flag = 0;
        FILE *fp;
        fp = fopen(output, "wb");
        if (!fp){
                printf("File not found!\n");
                exit(EXIT_FAILURE);
        }

         len = strlen(INVP);
         fwrite(INVP ,sizeof(char), len, fp);
         fwrite(&v, sizeof(char), 1, fp);
         fwrite(&count, sizeof(unsigned short), 1, fp);
         fwrite(&flag, sizeof(char), 1, fp);


	//cNote(arr->count, arr->note, &n1); 
//	printf("%c", (char)(arr->count));
        for (int i = 0; i < col; i++){
                fwrite(&arr[i].timestamp, sizeof(unsigned int), 1, fp);
//		arr[i].event = arr[i].event | 8;
                fwrite(&arr[i].event,sizeof(char),1, fp);
                fwrite(&arr[i].quantity, sizeof(unsigned char), 1, fp);
                unsigned char lenS = strlen(arr[i].sku);
                fwrite(&lenS, sizeof(unsigned char), 1, fp);
                fwrite(arr[i].sku, sizeof(char), lenS, fp);
                unsigned char lenN = strlen(arr[i].note);
                fwrite(&lenN, sizeof(unsigned char), 1, fp);
                fwrite(arr[i].note, sizeof(char), lenN, fp);
//        	cNote('5', arr[i].note, &n1); 
	}
        fclose(fp);
}


int sort(const void *a, const void *b){
	Record *t1, *t2;
	t1 = (Record *) a;
	t2 = (Record *) b;

        if (t1->timestamp > t2->timestamp)
                return 1;
        else if(t1->timestamp  ==  t2->timestamp)
                return 0;
	else
		return -1;
}

Record *arrayTime(struct Node *first){
		struct Node *temp;
		temp = first;
		Record *arr = (Record*) malloc((count) * sizeof(Record));

		int i = 0;
		while (temp != NULL){
			arr[i] = temp->packR;
			i ++;
			temp = temp->next;
		}
		return arr;
}

void printArray(Record *arr, int count){
	for (int i = 0; i < count; i ++){
		printf("%u\n", arr[i].timestamp);
	}

}

//void sortTime(Record *arr, int count){
//	qsort(arr, packRecord.count, sizeof(Record), sort);
//	printArray(arr, packRecord.count);
//}

void writeSort(char *output,Record *arr){
//	Record r;
	 int len;
	 unsigned char v = 1;
	 unsigned char flag = 0;
	FILE *fp;
	//first = NULL;
	//struct Node *temp = first;
	//Record *r = arrayTime(first);
	fp = fopen(output, "wb");
	if (!fp){
	        printf("File not found!\n");
        	exit(EXIT_FAILURE);
 	}

	//while (temp != NULL){
//		printf("%u\n", arr[0].timestamp);
	//}

//	printf("%hu\n", r[0].count);
//	qsort(arr, arr->count, sizeof(Record), sort);

//	fwrite(arr,sizeof(Record), count, fp);
//	qsort(arr, r.count, sizeof(Record), sort);
	 len = strlen(INVP);
	 fwrite(INVP ,sizeof(char), len, fp);
	 fwrite(&v, sizeof(char), 1, fp);
	 fwrite(&count, sizeof(unsigned short), 1, fp);
	 fwrite(&flag, sizeof(char), 1, fp);

	for (int i = 0; i < count; i++){
		fwrite(&arr[i].timestamp, sizeof(unsigned int), 1, fp);
		fwrite(&arr[i].event,sizeof(char),1, fp);
		fwrite(&arr[i].quantity, sizeof(unsigned char), 1, fp);
		unsigned char lenS = strlen(arr[i].sku);
		fwrite(&lenS, sizeof(unsigned char), 1, fp);
		fwrite(arr[i].sku, sizeof(char), lenS, fp);
		unsigned char lenN = strlen(arr[i].note);
		fwrite(&lenN, sizeof(unsigned char), 1, fp);
		fwrite(arr[i].note, sizeof(char), 1, fp);
	}
	fclose(fp);
}

struct Node *addToBack(struct Node *first, Record n){
        struct Node *newNode, *temp, *prev;
        newNode = (struct Node*) malloc(sizeof(struct Node));

        newNode->packR = n;
        newNode->next = NULL;

         if (first == NULL){
                first = newNode;
                return first;
        }
        prev = first;
        temp = first -> next;
        while (temp != NULL){
                prev = temp;
                temp = temp->next;
        }
        prev->next = newNode;
        return first;
}

void printLL(struct Node *first){
        struct Node *temp;
        temp = first;

        while (temp != NULL){
                printf("Timestamp: %u\n", temp->packR.timestamp);
		printf("Event: %u\n", temp->packR.event);
		printf("SKU Len: %ld\n", strlen(temp->packR.sku));
		printf("Item: %s\n", temp->packR.sku);
		printf("Quantity: %d\n", temp->packR.quantity);
		printf("Note Len: %ld\n", strlen(temp->packR.note));
                printf("Note: %s\n",temp->packR.note);
		printf("\n");
		temp = temp->next;
        }
}

void writeRecord(struct Node *first, FILE *record){
	struct Node *temp;
        temp = first;

        while (temp != NULL){
		fwrite(&temp->packR.timestamp, sizeof(unsigned int), 1, record);
		fwrite(&temp->packR.event, sizeof(char), 1, record);
		fwrite(&temp->packR.quantity, sizeof(unsigned char), 1, record);
		unsigned char lenSKU = strlen(temp->packR.sku);
		fwrite(&lenSKU, sizeof(unsigned char), 1, record);
		fwrite(temp->packR.sku, sizeof(char), lenSKU, record);
		unsigned char lenNote = strlen(temp->packR.note);
                fwrite(&lenNote, sizeof(unsigned char), 1, record);
                fwrite(temp->packR.note, sizeof(char), lenNote, record);
		temp = temp->next;
	}
}

void freeRecord(struct Node *first){
        struct Node *temp, *next;
        temp = first;
        while (temp != NULL){
                next = temp->next;
                free(temp->packR.sku);
		free(temp->packR.note);
		free(temp);
                temp = next;
        }
}

int checkDatetime(char *datetime){
	int d,M,y,h,m,s, check;
	check = sscanf(datetime, "%2d/%2d/%2d %2d:%2d:%2d", &d,&M,&y,&h,&m,&s);
	if (check != 6){
		return 1;
	}

	if ((M < 1) || (M > 12)){
		return 1;
	}
	if ((d < 1) || (d > 31)){
		return 1;
	}
	if ((h < 0 || h > 23)){
		return 1;
	}
	if ((m < 0) || (m > 59)){
		return 1;
	}
	if ((s < 0) || (s > 59)){
		return 1;
	}

	return 0;
}

int checkEvent(char *event, char *quantity){
	int q;
        sscanf(quantity, "%d", &q);

        if (strcmp(event, "IN") == 0){
                return 0;
        }
        if  (strcmp(event, "IN*") == 0){
                return 0;
        }

        if (strcmp(event, "OUT") == 0){
                return 0;
        }

        if  (strcmp(event, "OUT*") == 0){
                return 0;
        }

         if (strcmp(event, "ADJ") == 0){
                return 0;
        }
        if  (strcmp(event, "ADJ*") == 0){
                return 0;
        }

         if ((strcmp(event, "ALERT") == 0) && (q == 0)){
                 return 0;
        }
        if  (strcmp(event, "ALERT*") == 0){
                return 0;
        }

        return 1;
}

unsigned char checkEventBits(char *event){
	unsigned char e = 0;

	if (strcmp(event, "IN") == 0){
		e = e | IN;
	}
	if  (strcmp(event, "IN*") == 0){
		e = e | IN;
                e = e | 4;
	}

	if (strcmp(event, "OUT") == 0){
		e = e | OUT;
        }

        if  (strcmp(event, "OUT*") == 0){
		e = e | OUT;
		e = e | 4;
        }

	 if (strcmp(event, "ADJ") == 0){
                e = e | ADJ;
        }
        if  (strcmp(event, "ADJ*") == 0){
		 e = e | ADJ;
                 e = e | 4;
        }

	 if (strcmp(event, "ALERT") == 0){
                e = e | ALERT;
        }
        if  (strcmp(event, "ALERT*") == 0){
                 e = e | ALERT;
                 e = e | 4;
        }
	return e;
}

int checkItem(char *item){
	int len = strlen(item);
	if ((len >= 1) && (len <= MAX_SKU_LEN)){
		return 0;
	}
	return 1;
}

int checkQuantity(char *quantity){
	int q;
	sscanf(quantity, "%d", &q);
	if ((q >= MIN_QUANTITY) && (q <= MAX_QUANTITY)){
		return 0;
	}
	return 1;
}

int checkNote(char *note){

	int len = strlen(note);
	if ((len >= 1) && (len <= MAX_NOTE_LEN)){
		return 0;
	}
	return 1;
}

void removeN(char line[], char clean[]){
	int i = 0;
	while (line[i] != '\n'){
		clean[i] = line[i];
		i++;
	}
	clean[i] = '\0';
}


int isLeapYear(int year){
  if (year % 400 == 0)
    return 1;
  else if ((year % 4 == 0) && (year % 100 != 0))
    return 1;

  return 0;
}

int daysInMonth(int y, int m){
  if ((m == 4)||(m == 6)||(m == 9)||(m == 11))
    return 30;
  else if ((m == 2) && isLeapYear(y))
    return 29;
  else if ((m == 2) && (!isLeapYear(y)))
    return 28;
  else
    return 31;
}

int getUnixTime(int yr, int mon, int da, int hr, int min, int sec){

  int totalDays=0, seconds=0;

  //Calculate no. of seconds since 1970-01-01 00:00:00
  for (int y = 1970; y < yr; y++){
    if (isLeapYear(y))
      seconds += 86400*366;
    else
      seconds += 86400*365;
  }

  totalDays = da-1;

  for (int m=1 ; m < mon ; m++)
    totalDays += daysInMonth(yr, m);

  seconds += totalDays*86400 + hr*3600 + min*60 + sec;

  return seconds;
}

int unixTime(char *datetime){
  int d,M,y,h,m,s;
  sscanf(datetime, "%2d/%2d/%2d %2d:%2d:%2d", &d,&M,&y,&h,&m,&s);
  y = y + 2000;
  return getUnixTime(y,M,d,h,m,s);
}
// return linked list
void packFile(char *input, char *output){
 FILE *fp = fopen(input, "r");
 if (!fp){
	printf("File not found!\n");
	 exit(EXIT_FAILURE);
 }

 int q;//count = 0, q;
// struct Node *first = NULL;
 Record packRecord;
 char line[400];
 char clean[400];
 char *datetime, *event, *item, *quantity, *note;

 // Header
 fgets(line, sizeof(line), fp);
 removeN(line, clean); 

 if (strcmp(clean, "<datetime>|<event>|<item>|<quantity>|<note>") != 0){
		printf("No Header! Malformed Header! BYE!\n");
                printf("EXITING\n");
                exit(EXIT_FAILURE);
 }

 while (fgets(line, sizeof(line), fp) != NULL){

	removeN(line, clean);
	datetime = strtok(clean, "|");
	event = strtok(NULL, "|");
	item = strtok(NULL, "|");
        quantity = strtok(NULL, "|");
        note = strtok(NULL, "|");

	if (checkDatetime(datetime) == 1)
		continue;
	if (checkEvent(event, quantity) == 1)
		continue;
	if ((item == NULL) || (checkItem(item)) == 1)
                continue;
	if (checkQuantity(quantity) == 1)
                continue;
	if ((note == NULL) || (checkNote(note)) == 1)
                continue;

	packRecord.timestamp = unixTime(datetime);
	packRecord.event = checkEventBits(event);

	sscanf(quantity, "%d", &q);
	packRecord.quantity = q;

	packRecord.sku = (char*) malloc((strlen(item) + 1) * sizeof(char));
	strcpy(packRecord.sku, item);

	packRecord.note = (char*) malloc((strlen(note) + 1) * sizeof(char));
	strcpy(packRecord.note, note);

	count++;
	first = addToBack(first, packRecord);
}

 packRecord.count = count; //<< 8 | count >> 8;
// Record *arr = arrayTime(first);
// arrCollapsed(arr);
//qsort(arr, packRecord.count, sizeof(Record), sort);
//printArray(arr, packRecord.count);
//printf("Linked List: \n\n");
//printLL(first);

 fclose(fp);

 int len;
 unsigned char v = 1;
 unsigned char flag = 0;
 FILE *f;

 f = fopen(output, "wb");
 if (!f){
        printf("File not found!\n");
         exit(EXIT_FAILURE);
 }

 len = strlen(INVP);
 fwrite(INVP ,sizeof(char), len, f);
 fwrite(&v, sizeof(char), 1, f);
 fwrite(&packRecord.count, sizeof(unsigned short), 1, f);
 fwrite(&flag, sizeof(char), 1, f);
 writeRecord(first, f);
 fclose(f);
// freeRecord(first);
// return first;
}


void usage(){
        fprintf(stderr, "Usage: ./main [-i iArg] [-o oArg]\n");
        }

void packInventory(int argc, char *argv[]){
//	Record r;
	int opt;
        int iflag=0, oflag = 0, sflag = 0, cflag = 0;
        char *iArg=NULL, *oArg;

         while ((opt=getopt(argc, argv, "i:sco:"))!=-1){
                switch (opt){
                        case 'i':
                                iflag=1;
                                iArg=optarg;
                                break;
                         case 'o':
                                oflag=1;
                                oArg=optarg;
                                break;
			case 's':
                                sflag=1;
                                break;
			 case 'c':
                                cflag=1;
                                break;
			default:
                                usage();
                                exit(EXIT_FAILURE);
                                }
        }


        if ((iArg == NULL) || (oArg == NULL)){
                usage();
                exit(EXIT_FAILURE);
        }

        if ((iflag == 1) && (oflag == 1) && (sflag == 0) && (cflag == 0)){
                packFile(iArg, oArg);
	}
	if ((iflag == 1) && (oflag == 1) && (sflag == 1) && (cflag == 0)){
		packFile(iArg, oArg);
		//struct Node *list = packFile(iArg, oArg);
		printf("includes sflag\n");
		Record *arr = arrayTime(first);
//		printf("%u\n", arr[0].timestamp);
//		for (int i = 0; i < arr[0].count; i ++){
//               		 printf("%u\n", arr[i].timestamp);
//        	}

//		printf("%hu/n", list->packR.timestamp);
//		writeSort(oArg, arr);
//		printf("%hu\n", arr[0].count);
		qsort(arr, count, sizeof(Record), sort);
		printArray(arr, count);
		writeSort(oArg, arr);
	}
	if ((iflag == 1) && (oflag == 1) && (cflag == 1) && (sflag == 0)){
                printf("includes cflag\n");
		packFile(iArg, oArg);
		Record *arr = arrayTime(first);
		Record *arrC = arrCollapsed(arr);
		printArray(arrC, col);
		writeCollapse(oArg, arrC, count);
        }
	if ((iflag == 1) && (oflag == 1) && (cflag == 1) && (sflag == 1)){
                printf("includes cflag and sflag\n");
		 packFile(iArg, oArg);
                Record *arr = arrayTime(first);
		qsort(arr, count, sizeof(Record), sort);
                Record *arrC = arrCollapsed(arr);
//                qsort(arrC, col, sizeof(Record), sort);
                printArray(arrC, col);
                writeCollapse(oArg, arrC, count);
        }

//	else

}
