// Bozhan Liang 23209715
#pragma once

#define SUCCESS 1
#define FAILURE 0
#define MAX_NAME_LENGTH 64

typedef struct PCB
{
    int pid;
    char name[MAX_NAME_LENGTH];
} PCB;

struct List_item
{
    PCB *pcb;
    struct List_item *next;
};

typedef struct List_item List_item;

int insert(struct List_item *listHead, struct List_item *insertItem);
int delete(struct List_item *listHead, int pid);
void printList(struct List_item *listHead);
