// Bozhan Liang 23209715
#include <stddef.h>
#include <stdio.h>
#include "listfuncs.h"

#define isNULL(x) ((x) == NULL)

// This function returns the first node, which its next pid is bigger than the argument pid.
// Will retuern the last node if argument pid is bigger than all the nodes' pids.
// List_item *listHead: a pointer to the first node of a list
// pid: the pid for search
static List_item *getSmallerNode(List_item *listHead, int pid)
{
    // ret store the pointer for return
    List_item *ret = listHead;
    while (!isNULL(listHead) && !isNULL(listHead->pcb) && listHead->pcb->pid < pid)
    {
        ret = listHead;
        listHead = listHead->next;
    }
    return ret;
}

// insert a item to the list. will insert it to appropriate location
// will fail if insertItem is smaller than listHead, or duplicated pid found
// struct List_item *listHead: the first node of a list
// struct List_item *insertItem: the node to be inserted
int insert(struct List_item *listHead, struct List_item *insertItem)
{
    if (isNULL(insertItem) || isNULL(insertItem->pcb))
    {
        // Failure if the item to be inserted is NULL or PCB is NULL.
        return FAILURE;
    }

    int new_pid = insertItem->pcb->pid;
    // find the right place for insert.
    // the return value should be the node that has lower pid than new_pid,
    // and its next node has greater pid
    List_item *insertPast = getSmallerNode(listHead, new_pid);
    if (isNULL(insertPast) || isNULL(insertPast->pcb) || insertPast->pcb->pid >= new_pid)
    {
        // Failure if insertPast->pcb->pid is bigger or equal to new_pid.
        // No duplicate pids allowed.
        return FAILURE;
    }
    else if (!isNULL(insertPast->next) && (isNULL(insertPast->next->pcb) || (insertPast->next->pcb->pid <= new_pid)))
    {
        // Failure if insertPast->next->pcb->pid is smaller or equal to new_pid.
        // No duplicate pids allowed.
        return FAILURE;
    }

    // put the item in the linked list
    insertItem->next = insertPast->next;
    insertPast->next = insertItem;
    return SUCCESS;
}

// this function delete a node that has same pid as arg in the list
// this function will fail if pid not exist or the pid is the pid of listHead
// struct List_item *listHead: the first node of a list
// int pid: the pid to be deleted
int delete(struct List_item *listHead, int pid)
{
    if (isNULL(listHead) || isNULL(listHead->pcb) || listHead->pcb->pid >= pid)
    {
        // Cannot delete listHead or pid is smaller than listHead.
        return FAILURE;
    }

    List_item *deletePast = getSmallerNode(listHead, pid);
    if (isNULL(deletePast) || isNULL(deletePast->next) || isNULL(deletePast->next->pcb) || deletePast->next->pcb->pid != pid)
    {
        // Failure if unable to find the node to delete.
        return FAILURE;
    }

    // delete the node by setting its prev node's next to its next's next.
    deletePast->next = deletePast->next->next;
    return SUCCESS;
}

// this function print the list
// example: "[PID: 1, Name: init] - [PID: 2, Name: c] - [PID: 13, Name: d]\n"
// struct List_item *listHead: the first node of a list
void printList(struct List_item *listHead)
{
    while (!isNULL(listHead) && !isNULL(listHead->pcb))
    {
        printf("[PID: %d, Name: %s]", listHead->pcb->pid, listHead->pcb->name);
        listHead = listHead->next;
        // if there is next node, print " - "
        if (!isNULL(listHead) && !isNULL(listHead->pcb))
        {
            printf(" - ");
        }
    }
    printf("\n");
}
