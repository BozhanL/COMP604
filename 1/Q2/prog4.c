// A simple linked list
#include <stdio.h>

#define null 0

struct List_item {
  int item_num;
  struct List_item* next;
};


void main() {

  // Create five individual items
  struct List_item head = {0, null};
  struct List_item i1 = {1, null};
  struct List_item i2 = {2, null};
  struct List_item i3 = {3, null};
  struct List_item i4 = {4, null};

  // Now link them up in the order 0-1-2-3-4
  head.next = &i1;
  i1.next = &i2;
  i2.next = &i3;
  i3.next = &i4;

  // Go through the list and print the numbers in the order of the list
  struct List_item* current = &head;
  while (current != null) {
    printf("%d-", current->item_num);
    current = current->next;
  }
  printf("\n");
}
