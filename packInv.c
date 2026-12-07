/* packInv.c
 *
 * Author: Abduljalal Akhtar
 * ID: 3174231
 * Lab instructor: Hanan S.
 * Lecture instructor: Hanan S.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>
#include "sharedInv.h"
#include "packInv.h"

// Global linked list
struct Node *first;

Record *arrCollapsed(Record *arr, struct Node *first, int *recordsC){
		int num = getCount(first);
		Record *arrC = (Record*) malloc((num) * sizeof(Record));
		if (arrC == NULL){
			printf("Allocation failed\n");
			return NULL;
		}
		int i = 1, j =0;
		// start at the first record of collapsed records
		int collapse = 1;
		struct Node *prev = first, *temp = first->next;
		// assume the first is the smallest
		unsigned int earliestTime = arr[0].timestamp;
		while ((i < num) && (temp!= NULL)){
			// check each record with the previous
			if ((prev->date == temp->date ) && (arr[i-1].event == arr[i].event) && (arr[i-1].quantity == arr[i].quantity)
				 && ((strcmp(arr[i-1].sku, arr[i].sku)) == 0)
				 && ((strcmp(arr[i-1].note, arr[i].note)) == 0) && (collapse < 256)){
				if (arr[i].timestamp < earliestTime)
					earliestTime = arr[i].timestamp;
				collapse ++;
				i ++;
				prev = temp;
				temp = temp->next;
					}
			else{
				arrC[j].timestamp = earliestTime;
				arrC[j].event = arr[i-1].event;
				arrC[j].quantity = arr[i-1].quantity;
				arrC[j].sku = malloc(strlen(arr[i-1].sku) + 1);
				if (arrC[j].sku  == NULL){
                                         printf("Allocation failed\n");
                                                return NULL;
                                }
				strcpy(arrC[j].sku, arr[i-1].sku);
				// if records are collapsed, add the number to the first byte of the note
				// set the run length marker
				if (collapse > 1){
				arrC[j].event = arrC[j].event | 8;
				char *new_note = (char*) malloc(sizeof(char) * (strlen(arr[i-1].note) + 2));
				if (new_note == NULL){
					 printf("Allocation failed\n");
                        			return NULL;
				}
				sprintf(new_note,"%c%s",collapse, arr[i-1].note);
				arrC[j].note = malloc(strlen(new_note) + 1);
				if (arrC[j].note  == NULL){
                                         printf("Allocation failed\n");
                                                return NULL;
                                }
				strcpy(arrC[j].note, new_note);
				}
				else{

				arrC[j].note = malloc(strlen(arr[i-1].note) + 1);
                                if (arrC[j].note  == NULL){
                                         printf("Allocation failed\n");
                                                return NULL;
                                }
				strcpy(arrC[j].note, arr[i-1].note);
				}
				// reset collapsed number for next records
				collapse = 1;
				// move to the first time of the next record
				earliestTime = arr[i].timestamp;
				i++;
				j++;
				prev = temp;
				temp = temp->next;
			}
		}
	// assign the last record
	arrC[j].timestamp = earliestTime;
        arrC[j].event = arr[i-1].event;
        arrC[j].quantity = arr[i-1].quantity;
        arrC[j].sku = malloc(strlen(arr[i-1].sku) + 1);
	if (arrC[j].sku  == NULL){
                          printf("Allocation failed\n");
                          return NULL;
                                }
        strcpy(arrC[j].sku, arr[i-1].sku);
        if (collapse > 1){
        	arrC[j].event = arrC[j].event | 8;
        	char *new_note = (char*) malloc(sizeof(char) * (strlen(arr[i-1].note) + 2));
        	if (new_note  == NULL){
                                  printf("Allocation failed\n");
                                  return NULL;
                                }
		sprintf(new_note,"%c%s",collapse, arr[i-1].note);
        	arrC[j].note = malloc(strlen(new_note) + 1);
        	if (arrC[j].note  == NULL){
                                      printf("Allocation failed\n");
                                      return NULL;
                                }
		strcpy(arrC[j].note, new_note);
        }
        else{
        	arrC[j].note = malloc(strlen(arr[i-1].note) + 1);
		if (arrC[j].note  == NULL){
                                      printf("Allocation failed\n");
                                      return NULL;
                                }
	strcpy(arrC[j].note, arr[i-1].note);
        }
      	j++;
	// get the count of the collapsed array
	*recordsC = j;
	return arrC;
}


void freeCollapsed(Record *arr, int count){
	for (int i = 0; i < count; i++){
		free(arr[i].sku);
		free(arr[i].note);
	}
	free(arr);
}


void writeCollapse(char *output, Record *arr, int c){
        int len;
        unsigned char v = 1;
        unsigned char flag = 0;
	// get count of collapsed array
	unsigned short countC = c;
	countC = (countC << 8) | (countC >> 8);
	int count = c;
        FILE *fp;
        fp = fopen(output, "wb");
        if (!fp){
                printf("File not found!\n");
                exit(EXIT_FAILURE);
        }

         len = strlen(INVP);
         fwrite(INVP ,sizeof(char), len, fp);
         fwrite(&v, sizeof(char), 1, fp);
         fwrite(&countC, sizeof(unsigned short), 1, fp);
         fwrite(&flag, sizeof(char), 1, fp);

        for (int i = 0; i < count; i++){
		// convert to big endian order
		unsigned int time = arr[i].timestamp;
                time = (time <<24) | (time >> 24) | (time & 0x00FFFF00);
                unsigned int byte2 = (time & 0x0000FF00);
                unsigned int byte3 = (time & 0x00FF0000);
                time = (byte2 << 8) | (time & 0xFF0000FF);
                time = (byte3 >> 8) | (time & 0xFFFF00FF);



                fwrite(&time, sizeof(unsigned int), 1, fp);
                fwrite(&arr[i].event,sizeof(char),1, fp);
                fwrite(&arr[i].quantity, sizeof(unsigned char), 1, fp);
                unsigned char lenS = strlen(arr[i].sku);
                fwrite(&lenS, sizeof(unsigned char), 1, fp);
                fwrite(arr[i].sku, sizeof(char), lenS, fp);
                unsigned char lenN = strlen(arr[i].note);
                fwrite(&lenN, sizeof(unsigned char), 1, fp);
                fwrite(arr[i].note, sizeof(char), lenN, fp);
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
		int count = getCount(first);
		Record *arr = (Record*) malloc((count) * sizeof(Record));
		 if (arr == NULL){
                        printf("Allocation failed\n");
                        return NULL;
                }

		int i = 0;
		while (temp != NULL){
			arr[i] = temp->packR;
			i ++;
			temp = temp->next;
		}
		return arr;
}

void writeSort(char *output,Record *arr, struct Node *first){
	int len;
	// get count and convert to big endian order
	unsigned short sCount = getCount(first);
	sCount = (sCount << 8) | (sCount >> 8);
	int count = getCount(first);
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
	 fwrite(&sCount, sizeof(unsigned short), 1, fp);
	 fwrite(&flag, sizeof(char), 1, fp);

	for (int i = 0; i < count; i++){
		// convert to big endian order
		unsigned int time = arr[i].timestamp;
                time = (time <<24) | (time >> 24) | (time & 0x00FFFF00);
                unsigned int byte2 = (time & 0x0000FF00);
                unsigned int byte3 = (time & 0x00FF0000);
                time = (byte2 << 8) | (time & 0xFF0000FF);
                time = (byte3 >> 8) | (time & 0xFFFF00FF);



		fwrite(&time, sizeof(unsigned int), 1, fp);
		fwrite(&arr[i].event,sizeof(char),1, fp);
		fwrite(&arr[i].quantity, sizeof(unsigned char), 1, fp);
		unsigned char lenS = strlen(arr[i].sku);
		fwrite(&lenS, sizeof(unsigned char), 1, fp);
		fwrite(arr[i].sku, sizeof(char), lenS, fp);
		unsigned char lenN = strlen(arr[i].note);
		fwrite(&lenN, sizeof(unsigned char), 1, fp);
		fwrite(arr[i].note, sizeof(char), lenN, fp);
	}
	fclose(fp);
}

struct Node *addToBack(struct Node *first, Record n, unsigned int d){
        struct Node *newNode, *temp, *prev;
        newNode = (struct Node*) malloc(sizeof(struct Node));

        newNode->packR = n;
	newNode->date = d;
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

void writeRecord(struct Node *first, FILE *record){
	struct Node *temp;
        temp = first;

        while (temp != NULL){
		// convert to big endian order
		unsigned int time = temp->packR.timestamp;
		time = (time <<24) | (time >> 24) | (time & 0x00FFFF00);
		unsigned int byte2 = (time & 0x0000FF00);
		unsigned int byte3 = (time & 0x00FF0000);
		time = (byte2 << 8) | (time & 0xFF0000FF);
		time = (byte3 >> 8) | (time & 0xFFFF00FF);

		fwrite(&time, sizeof(unsigned int), 1, record);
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
	// read time from string
	check = sscanf(datetime, "%2d/%2d/%2d %2d:%2d:%2d", &d,&M,&y,&h,&m,&s);
	if (check != 6){
		return 1;
	}
	// check individual time requirments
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
	// read quantity from string
        sscanf(quantity, "%d", &q);
	// check each valid event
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
        if  ((strcmp(event, "ALERT*") == 0) && (q == 0)){
                return 0;
        }

        return 1;
}

unsigned char checkEventBits(char *event){
	// variable to set bits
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
	// read quantity from string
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

int unixDate(char *datetime){
 int d,M,y,h,m,s;
  sscanf(datetime, "%2d/%2d/%2d %2d:%2d:%2d", &d,&M,&y,&h,&m,&s);
  y = y + 2000;
  // get only the date
  return getUnixTime(y,M,d,0,0,0);
}


unsigned short getCount(struct Node *first){
	struct Node *temp = first;
	unsigned short count = 0;
	while (temp != NULL){
		// count how many records stored in linked list
		count ++;
		temp = temp->next;
	}
	return count;
}


int packFile(char *input, char *output){
 FILE *fp = fopen(input, "r");
 // check if file exists
 if (!fp){
	printf("File not found!\n");
	 exit(EXIT_FAILURE);
 }

 int q;
 Record packRecord;
 unsigned int date;
 char line[400];
 char clean[400];
 char *datetime, *event, *item, *quantity, *note;

 // Get header
 fgets(line, sizeof(line), fp);
 removeN(line, clean);
 // check Header
 if (strcmp(clean, "<datetime>|<event>|<item>|<quantity>|<note>") != 0){
		printf("No Header! Malformed Header! BYE!\n");
                printf("EXITING\n");
		fclose(fp);
                return 1;
 }
 // Get records from the file
 while (fgets(line, sizeof(line), fp) != NULL){
	removeN(line, clean);
	datetime = strtok(clean, "|");
	event = strtok(NULL, "|");
	item = strtok(NULL, "|");
        quantity = strtok(NULL, "|");
        note = strtok(NULL, "|");
	// check if records are valid
	if ((datetime == NULL) || (checkDatetime(datetime)) == 1)
		continue;
	if ((event == NULL) || (quantity == NULL) || (checkEvent(event, quantity)) == 1)
		continue;
	if ((item == NULL) || (checkItem(item)) == 1)
                continue;
	if ((quantity == NULL) || (checkQuantity(quantity)) == 1)
                continue;
	if ((note == NULL) || (checkNote(note)) == 1)
              continue;

	// add records to struct and to linked list
	date = unixDate(datetime);
	packRecord.timestamp = unixTime(datetime);
	packRecord.event = checkEventBits(event);
	// change quantity to int
	sscanf(quantity, "%d", &q);
	packRecord.quantity = q;

	packRecord.sku = (char*) malloc((strlen(item) + 1) * sizeof(char));
	if (packRecord.sku == NULL){
		printf("Failed Allocation\n");
		return 1;
	}
	strcpy(packRecord.sku, item);

	packRecord.note = (char*) malloc((strlen(note) + 1) * sizeof(char));
	if (packRecord.note == NULL){
                printf("Failed Allocation\n");
                return 1;
        }
	strcpy(packRecord.note, note);

	first = addToBack(first, packRecord, date);
}

 unsigned short recordCount = getCount(first);
 // change to big endian
 recordCount = (recordCount<< 8) | (recordCount >> 8);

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

 // Write header to binary file
 len = strlen(INVP);
 fwrite(INVP ,sizeof(char), len, f);
 fwrite(&v, sizeof(char), 1, f);

 fwrite(&recordCount, sizeof(unsigned short), 1, f);
 fwrite(&flag, sizeof(char), 1, f);
 // write records to binary file
 writeRecord(first, f);
 fclose(f);
 return 0;
}


void usage(){
        fprintf(stderr, "Usage: ./main [-i input.log] [-s] [c] [-o out.bin]\n");
        }

void packInventory(int argc, char *argv[]){
	optind = 1;
	int opt;
        int iflag=0, oflag = 0, sflag = 0, cflag = 0, uflag = 0;
        char *iArg=NULL, *oArg = NULL;

         while ((opt=getopt(argc, argv, "i:o:scu"))!=-1){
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
			case 'u':
				uflag = 1;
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
	// usage call for -u
	if (uflag == 1){
                usage();
                exit(EXIT_FAILURE);
        }
	// call without -s or -c
        if ((iflag == 1) && (oflag == 1) && (sflag == 0) && (cflag == 0)){
                packFile(iArg, oArg);
		freeRecord(first);
		first = NULL;
	}
	// call with -s
	if ((iflag == 1) && (oflag == 1) && (sflag == 1) && (cflag == 0)){
		packFile(iArg, oArg);
		int count = getCount(first);
		Record *arr = arrayTime(first);
		qsort(arr, count, sizeof(Record), sort);
		writeSort(oArg, arr, first);
		freeRecord(first);
		free(arr);
		first = NULL;
	}
	// call with -c
	if ((iflag == 1) && (oflag == 1) && (cflag == 1) && (sflag == 0)){
		packFile(iArg, oArg);
		Record *arr = arrayTime(first);
		int c = 0;
		Record *arrC = arrCollapsed(arr, first, &c);
		writeCollapse(oArg, arrC, c);
		freeRecord(first);
                free(arr);
		freeCollapsed(arrC, c);
       		first = NULL;
	}
	// call with -s and -c
	if ((iflag == 1) && (oflag == 1) && (cflag == 1) && (sflag == 1)){
		packFile(iArg, oArg);
		int rc = 0;
                Record *arr = arrayTime(first);
                Record *arrC = arrCollapsed(arr, first, &rc);
                qsort(arrC, rc, sizeof(Record), sort);
                writeCollapse(oArg, arrC, rc);
		freeRecord(first);
                free(arr);
                freeCollapsed(arrC, rc);
		first = NULL;
        }
}
