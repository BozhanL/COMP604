// Bozhan Liang 23209715
#include <stddef.h>
#include <stdio.h>
#include "listfuncs.h"

int main()
{
    PCB pa = {1, "init"};
    List_item a = {&pa, NULL};
    List_item *listHead = &a;
    printList(listHead);

    PCB pb = {7, "b"};
    List_item b = {&pb, NULL};
    // Insert should be successful
    if (insert(listHead, &b) == FAILURE)
    {
        printf("Insert failed\n");
        return 1;
    }
    printList(listHead);

    PCB pc = {2, "c"};
    List_item c = {&pc, NULL};
    // Insert should be successful
    if (insert(listHead, &c) == FAILURE)
    {
        printf("Insert failed\n");
        return 1;
    }
    printList(listHead);

    PCB pd = {13, "d"};
    List_item d = {&pd, NULL};
    // Insert should be successful
    if (insert(listHead, &d) == FAILURE)
    {
        printf("Insert failed\n");
        return 1;
    }
    printList(listHead);

    PCB pe = {13, "e"};
    List_item e = {&pe, NULL};
    // Insert should be failed, no duplicate pids allowed
    if (insert(listHead, &e) != FAILURE)
    {
        printf("Insert failed\n");
        return 1;
    }
    printList(listHead);

    PCB pf = {0, "f"};
    List_item f = {&pf, NULL};
    // Insert should be failed, pid must be greater than listHead
    if (insert(listHead, &f) != FAILURE)
    {
        printf("Insert failed\n");
        return 1;
    }
    printList(listHead);

    // Delete should be successful
    if (delete(listHead, 7) == FAILURE)
    {
        printf("Delete failed\n");
        return 1;
    }
    printList(listHead);

    // Delete should be failed, cannot delete init process
    if (delete(listHead, 1) != FAILURE)
    {
        printf("Delete failed\n");
        return 1;
    }
    printList(listHead);

    // Delete should be failed, pid not exist
    if (delete(listHead, 999) != FAILURE)
    {
        printf("Delete failed\n");
        return 1;
    }
    printList(listHead);

    // Delete should be failed, pid not exist
    if (delete(listHead, 3) != FAILURE)
    {
        printf("Delete failed\n");
        return 1;
    }
    printList(listHead);

    // Delete should be successful
    if (delete(listHead, 13) == FAILURE)
    {
        printf("Delete failed\n");
        return 1;
    }
    printList(listHead);

    return 0;
}
