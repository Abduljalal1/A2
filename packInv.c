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

// blank line check
// ALERT and quantity check
// getopt
// sorting
// big-endian order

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
                printf("%u\n", temp->packR.timestamp);
                printf("%ld\n", strlen(temp->packR.note));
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

int checkDatetime(char *datetime){
        int d,M,y,h,m,s, check;
        check = sscanf(datetime, "%2d/%2d/%2d %2d:%2d:%2d", &d,&M,&y,&h,&m,&s);
        if (check != 6){
                //printf("BAAAADDDD!\n");
                return 1;
        }



        if ((h < 0 || h > 23)){
                return 1;
        }


        return 0;
}


int checkEvent(char *event){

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

         if (strcmp(event, "ALERT") == 0){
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
        printf("NOT WORKING\n");
        return 1;

}


unsigned int unixTime(char *datetime){
  int d,M,y,h,m,s;
  struct tm unix;
  sscanf(datetime, "%2d/%2d/%2d %2d:%2d:%2d", &d,&M,&y,&h,&m,&s);

 unix.tm_mday = d;
 unix.tm_mon = M - 1;
 unix.tm_year = y + 100;
 unix.tm_hour = h;
 unix.tm_min = m;
 unix.tm_sec = s;
 //printf("%ld\n", mktime(&unix));

 return mktime(&unix);

}

void packFile(char *input, char *output){
 FILE *fp = fopen(input, "r");
 if (!fp){
        printf("File not found!\n");
         exit(EXIT_FAILURE);
 }

 int count = 0;
 struct Node *first = NULL;
 Record packRecord;
 char line[400];
 char *datetime, *event, *item, *quantity, *note;
 // Header
 fgets(line, sizeof(line), fp);

 if (strcmp(line, "<datetime>|<event>|<item>|<quantity>|<note>\n") != 0){
         printf("No Header! Malformed Header! BYE!\n");
                printf("EXITING\n");
                exit(EXIT_FAILURE);
 }

 while (fgets(line, sizeof(line), fp) != NULL){
        // event == Alert && quantity != 0 -> continue
//        printf("%s", line);

        datetime = strtok(line, "|");
        event = strtok(NULL, "|");
        item = strtok(NULL, "|");
        quantity = strtok(NULL, "|");

        note = strtok(NULL, "|");
//      printf(">%s<\n", note);
        if (checkDatetime(datetime) == 1)
                continue;

        if (checkEvent(event) == 1)
                continue;

        if ((item == NULL) || (checkItem(item)) == 1)
                continue;

        if (checkQuantity(quantity) == 1)
                continue;

        if ((note == NULL) || (checkNote(note)) == 1)
                continue;
//      if ((strcmp(event, "ALERT") == 0) && (quantity != 0)){
//              continue;
//      }
        int q;
        sscanf(quantity, "%d", &q);
        count++;
        packRecord.timestamp = unixTime(datetime);
        packRecord.event = checkEventBits(event);
        packRecord.quantity = q;
        packRecord.sku = (char*) malloc((strlen(item) + 1) * sizeof(char));
        strcpy(packRecord.sku, item);
        packRecord.note = (char*) malloc((strlen(note) + 1) * sizeof(char));
        strcpy(packRecord.note, note);


        first = addToBack(first, packRecord);
//      printf("%s\n", datetime);
//      printf("%s\n", event);
//      printf("%s\n", item);
//      printf("%s\n", quantity);
//      printf("%s\n", note);
}
// printLL(first);
 packRecord.count = count << 8;
 fclose(fp);
// struct Node *back = NULL;
// printf("%u\n", back->packR.timestamp);
 unsigned int len;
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

}
