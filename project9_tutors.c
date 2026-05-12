
//Author: Amelie Hockaday
/*Purpose: Modify a code that manages a list of tutors. The code will add tutors in alphabetical order by last name, then first name;
   If last and first are equal, insert AFTER existing duplicates. if first and last name and email match, delete tutor.
   Users may search by level, print the list, and clear the list on quit.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define EMAIL_LEN 100
#define NAME_LEN 30
#define LEVEL_LEN 30

struct tutor{
    char first[NAME_LEN+1];
    char last[NAME_LEN+1];
    char email[EMAIL_LEN+1];
    int preferences[3];
    struct tutor *next;
};

struct tutor *add_to_list(struct tutor *list);
struct tutor *delete_from_list(struct tutor *list);  // added prototype
void search_list(struct tutor *list);
void print_list(struct tutor *list);
void clear_list(struct tutor *list);
int read_line(char str[], int n);

/**********************************************************
 * main: Prompts the user to enter an operation code,
 *       then calls a function to perform the requested
 *       action. Repeats until the user enters the
 *       command 'q'. Prints an error message if the user
 *       enters an illegal code.
 **********************************************************/
int main(){
  char code;

  struct tutor *tutor_list = NULL;
  printf("Operation Code: a for adding to the list, s for searching, d for deleting from the list, p for printing the list; q for quit.\n");
  for (;;) {
    printf("Enter operation code: ");
    scanf(" %c", &code);
    while (getchar() != '\n')   /* skips to end of line */
      ;
    switch (code) {
        case 'a': tutor_list = add_to_list(tutor_list); break;
        case 'd': tutor_list = delete_from_list(tutor_list); break;
        case 's': search_list(tutor_list); break;
        case 'p': print_list(tutor_list); break;
        case 'q': clear_list(tutor_list); return 0;

        default: printf("Illegal code\n");
    }
    printf("\n");
  }
}

// Add tutor to list; List is in ascending order of last name, then first name.
// If last and first names are equal to existing entries, insert AFTER duplicates.
struct tutor *add_to_list(struct tutor *list){

    struct tutor *cur, *prev, *new_node;

    new_node = malloc(sizeof(struct tutor));
    if (new_node == NULL) {
        printf("Database is full.\n");
        return list;
    }

    printf("Enter last name: ");
    read_line(new_node->last, NAME_LEN);
    printf("Enter first name: ");
    read_line(new_node->first, NAME_LEN);
    printf("Enter email address: ");
    read_line(new_node->email, EMAIL_LEN);
    printf("Enter preferences: ");
    scanf("%d %d %d",
          &new_node->preferences[0],
          &new_node->preferences[1],
          &new_node->preferences[2]);

    // flush leftover input after preferences
    while (getchar() != '\n');
    new_node->next = NULL;

    /* Ordered insertion:
       - Compare by last name first.
       - If equal, compare by first name.
       - If names equal, keep moving forward to insert AFTER duplicates.
    */
    prev = NULL;
    cur = list;

    while(cur != NULL){
      int cmp_last = strcmp(new_node->last, cur->last);
      if (cmp_last < 0) {
          // new last comes before current -> insert here
          break;
      } else if (cmp_last > 0) {
          // new last comes after -> advance
          prev = cur;
          cur = cur->next;
      } else {
          // last names equal: compare first names
          int cmp_first = strcmp(new_node->first, cur->first);
          if (cmp_first < 0) {
              // new first comes before -> insert here
              break;
          } else {
              // equal or greater: advance (insert AFTER duplicates)
              prev = cur;
              cur = cur->next;
          }
      }
    }

    // link new_node between prev and cur
    if (prev == NULL) {
      new_node->next = list;
      return new_node;
    } else{
      new_node->next = cur;
      prev->next = new_node;
      return list;
    }
}

// delete node if tutor matches email, first name, and last name
struct tutor *delete_from_list(struct tutor *list){
    if (list == NULL) {
        // empty list returns NULL
        return NULL;
    }

    char last[NAME_LEN+1], first[NAME_LEN+1], email[EMAIL_LEN+1];

    printf("Enter last name: ");
    read_line(last, NAME_LEN);
    printf("Enter first name: ");
    read_line(first, NAME_LEN);
    printf("Enter email address: ");
    read_line(email, EMAIL_LEN);

    struct tutor *cur = list, *prev = NULL;

    while (cur != NULL) {
        if(strcmp(cur->last, last) == 0 &&
           strcmp(cur->first, first) == 0 &&
           strcmp(cur->email, email) == 0) {
            // find and delete node
            if (prev == NULL) {
                list = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            printf("tutor deleted");
            return list;
        }
        prev = cur;
        cur = cur->next;
    }
    // output if no match is found
    printf("tutor does not exist");
    return list;
}

void search_list(struct tutor *list){
  int index = -1;
  char level[LEVEL_LEN+1];
  printf("Enter level: ");
  read_line(level, LEVEL_LEN+1);

  if (strcmp(level, "elementary") == 0) index = 0;
  else if (strcmp(level, "middle") == 0) index = 1;
  else if (strcmp(level, "high") == 0) index = 2;

  if (index == -1) {
    printf("Invalid level\n");
    return;
  }

  int found = 0;
  for (struct tutor *cur = list; cur != NULL; cur = cur->next) {
    if (cur->preferences[index] == 1) {
      printf("%-12s%-12s%-30s%5d%5d%5d\n",
             cur->last, cur->first, cur->email,
             cur->preferences[0], cur->preferences[1], cur->preferences[2]);
      found = 1;
    }
  }
  if (!found) {
    printf("not found\n");
  }
}

void print_list(struct tutor *list){
    for (struct tutor *cur = list; cur != NULL; cur = cur->next) {
      printf("%-12s%-12s%-30s%5d%5d%5d\n",
             cur->last, cur->first, cur->email,
             cur->preferences[0], cur->preferences[1], cur->preferences[2]);
    }
}

void clear_list(struct tutor *list){
  struct tutor *cur;
  while (list != NULL) {
    cur = list;
    list = list->next;
    free(cur);
  }
}

int read_line(char str[], int n)
{
  int ch, i = 0;

  while (isspace(ch = getchar()))
    ;
  str[i++] = ch;
  while ((ch = getchar()) != '\n') {
    if (i < n)
      str[i++] = ch;
   }
   str[i] = '\0';
   return i;
}