/* packInv.c
 *
 * Author: <TODO: your name here>
 * Lab instructor: <TODO: Your lab instructor's name here>
 * Lecture instructor: <TODO: Your lecture instructor's name here>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>
#include "sharedInv.h"
#include "packInv.h"

// sorting
// big-endian order
// -s, -c flags

int sort(const void*a, const void*b){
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
                Record *arr = (Record*) malloc((temp->packR.count) * sizeof(Record));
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

void sortTime(Record *arr, int count){
//      qsort(arr, packRecord.count, sizeof(Record), sort);
//      printArray(arr, packRecord.count);
}

void writeSort(char *output, Record *arr){
        Record r;
        FILE *fp;
        fp = fopen(output, "wb");
        if (!fp){
                printf("File not found!\n");
                exit(EXIT_FAILURE);
        }
        qsort(arr, r.count, sizeof(Record), sort);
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
                printf("Event: %c\n", temp->packR.event);
                printf("SKU Len: %ld\n", strlen(temp->packR.sku));
                printf("Item: %s\n", temp->packR.sku);
                printf("Quantity: %c\n", temp->packR.quantity);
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
                //printf("worked\n");
                return 0;
        }

        return 1;
}

int checkQuantity(char *quantity){
        int q;
        sscanf(quantity, "%d", &q);
        if ((q >= MIN_QUANTITY) && (q <= MAX_QUANTITY)){
                //printf("WORKED!\n");
                return 0;
        }
        else{
                //printf("NOOOOO!\n");
                return 1;
        }
}

int checkNote(char *note){

        int len = strlen(note);
        if ((len >= 1) && (len <= MAX_NOTE_LEN)){
                return 0;
        }
        //printf("NOT WORKING\n");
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

void packFile(char *input, char *output){
 FILE *fp = fopen(input, "r");
 if (!fp){
        printf("File not found!\n");
         exit(EXIT_FAILURE);
 }

 int count = 0, q;
 struct Node *first = NULL;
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
//      printf("%s", clean);
        datetime = strtok(clean, "|");
        event = strtok(NULL, "|");
        item = strtok(NULL, "|");
        quantity = strtok(NULL, "|");
        note = strtok(NULL, "|");
//      printf(">%s<\n", note);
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
//      printf("%s|", datetime);
//      printf("%s|", event);
//      printf("%s|", item);
//      printf("%s|", quantity);
//      printf("%s\n", note);
}

// printLL(first);
 packRecord.count = count; //<< 8 | count >> 8;

 Record *arr = arrayTime(first);
//for (int j = 0; j < packRecord.count; j ++){
//              printf("%d\n", arr[j]);
//      }
//printf("Before:\n");
//printLL(first);
//printArray(arr, packRecord.count);
//qsort(arr, packRecord.count, sizeof(Record), sort);
//printf("\nAfter:\n");
//printArray(arr, packRecord.count);
printf("Linked List: \n\n");
printLL(first);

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
 // left shift by 8

 fwrite(&packRecord.count, sizeof(unsigned short), 1, f);
 fwrite(&flag, sizeof(char), 1, f);

 writeRecord(first, f);

 fclose(f);

 freeRecord(first);

// return arr;
}


void usage(){
        fprintf(stderr, "Usage: ./main [-i iArg] [-o oArg]\n");
        }

void packInventory(int argc, char *argv[]){
        int opt;
        int iflag=0, oflag, sflag;
        char *iArg=NULL, *oArg;

         while ((opt=getopt(argc, argv, "i:so:"))!=-1){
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
                        default:
                                usage();
                                exit(EXIT_FAILURE);
                                }
        }


        if ((iArg == NULL) || (oArg == NULL)){
                usage();
                exit(EXIT_FAILURE);
        }

        if ((iflag == 1) && (oflag == 1)){// && (sflag == 0)){
                packFile(iArg, oArg);
        }
//      if ((iflag == 1) && (oflag == 1) && (sflag == 0)){
//              packFile(iArg, oArg);
//              Record *arr = packFile(iArg, oArg);
//              writeSort(oArg, arr);
//              printArray(arr, arr->count);
//      }
}







