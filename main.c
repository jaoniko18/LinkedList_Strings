#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node
{
    char *str;
    struct Node *next;
} Node;

typedef struct StrList
{
    struct Node *head;
} StrList;

void StrList_insertLast(StrList *list, const char *newStr)
{
    // 1. allocating new node
    Node *newNode = malloc(sizeof(Node));
    if (!newNode)
        return;
    newNode->str = malloc(strlen(newStr) + 1);
    if (!newNode->str)
    {
        free(newNode);
        return;
    }

    // 2. copy string into node
    strcpy(newNode->str, newStr);
    newNode->next = NULL;

    // 3. if list is empty -> new node becomes head
    if (list->head == NULL)
    {
        list->head = newNode;
        return;
    }

    // 4. otherwise walk to the last node
    Node *curr = list->head;
    while (curr->next != NULL)
    {
        curr = curr->next;
    }

    // 5. attaching new node at the end of the list
    curr->next = newNode;
}

void insestWords(StrList *list, int numWords)
{
    char *curStr;
    if (numWords <= 0)
        return;
    for (int i = 0; i < numWords; i++)
    {
        printf("Enter a word number %d: ", i);
        scanf("%99s", curStr);
        StrList_insertLast(list, curStr);
    }
}

StrList *createList()
{
    StrList *list = malloc(sizeof(StrList));
    if (!list)
        return NULL;
    list->head = NULL;
    return list;
}

void strIndex(StrList *list, int i, const char *str)
{
    if (list == NULL)
        return;
    int count = listSize(list);
    if (str == NULL)
        return;
    if (i < 0 || i > count)
        return;
    if (i == count)
    {
        StrList_insertLast(list, str);
        return;
    }
    // creating new node
    Node *newNode = malloc(sizeof(Node));
    if (!newNode)
        return;
    newNode->str = malloc(strlen(str) + 1);
    if (!newNode->str)
    {
        free(newNode);
        return;
    }
    strcpy(newNode->str, str);

    if (i == 0)
    {
        newNode->next = list->head;
        list->head = newNode;
        return;
    }

    Node *curr = list->head;
    for (int j = 0; j < i - 1; j++)
    {
        curr = curr->next;
    }
    newNode->next = curr->next;
    curr->next = newNode;
}

int listSize(StrList *list)
{
    int count = 0;
    Node *curr = list->head;
    while (curr != NULL)
    {
        count++;
        curr = curr->next;
    }
    return count;
}

void printList(StrList *list)
{
    if (list == NULL)
        return;
    int size = listSize(list);
    if (size == 0)
        return;
    Node *curr = list->head;
    for (int i = 0; i < size - 1; i++)
    {
        printf("%s", curr->str);
        printf(" ");
        curr = curr->next;
    }
    printf("%s", curr->str);
}

void printIndex(StrList *list, int index)
{
    if (list == NULL)
        return;
    if (index < 0)
        return;
    Node *curr = list->head;
    for (int i = 0; i < index && curr != NULL; i++)
    {
        curr = curr->next;
    }
    if (curr = NULL)
        return;
    printf("%s", curr->str);
}

void charNumber(StrList *list)
{
    if (list == NULL)
        return;
    int number = 0;
    Node *curr = list->head;
    while (curr != NULL)
    {
        number += strlen(curr->str);
        curr = curr->next;
    }
    printf("%d\n", number);
}

void strNumber(StrList *list, const char *str)
{
    if (list == NULL || str == NULL)
        return;
    Node *curr = list->head;
    int count = 0;
    while (curr != NULL)
    {
        if (strcmp(curr->str, str) == 0)
            count++;
        curr = curr->next;
    }
    printf("%d\n", count);
}

void deleteStr(StrList *list, const char *str)
{
    if (!list || !list->head || str == NULL)
    {
        return;
    }
    if (strcmp(list->head->str, str) == 0)
        deleteHead(list);
    Node *curr = list->head;

    while (curr != NULL)
    {
        if (curr->next != NULL)
        {
            if (strcmp(curr->next->str, str) == 0)
            {
                Node *deleteNode = curr->next;
                curr->next = deleteNode->next;

                free(deleteNode->str);
                free(deleteNode);
            }
        }
        else
        {
            curr = curr->next;
        }
    }
}

void deleteHead(StrList *list)
{
    if (!list || !list->head)
        return;
    Node *oldHead = list->head;
    list->head = list->head->next;

    free(oldHead->str);
    free(oldHead);
}

void deleteIndex(StrList *list, int index)
{
    if (list == NULL || !list->head || index < 0)
        return;
    if (index == 0)
    {
        deleteHead(list);
        return;
    }
    Node *curr = list->head;
    for (int i = 0; i < index - 1 && curr != NULL; i++)
    {
        curr = curr->next;
    }

    Node *deleteNode = curr->next;
    if (curr->next == NULL)
        return;
    curr->next = deleteNode->next;
    free(deleteNode->str);
    free(deleteNode);
}

int main()
{
    StrList *list = createList();
    char A = 'A';
    char key;
    int numWords;
    printf("Click 'A': ");
    scanf("%c", key);
    if (key == 'A')
    {
        printf("Enter number of words: ");
        scanf("%d", &numWords);
        insestWords(list, numWords);
    }
    else
    {
        printf("wrong input ");
    }
    return -1;
}
