#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
  char *string;          // pointer to first char of a string
  struct Node *next;     // pointer to next node
  struct Node *previous; // pointer to previous node
};

struct Node *createNode(const char *str)
{
  struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
  if (newNode == NULL)
  {
    printf("Failed to allocate new node");
    exit(1);
  }

  newNode->string = (char *)malloc(sizeof(strlen(str) + 1));
  if (newNode->string == NULL)
  {
    printf("Failed to allocate string");
    exit(1);
  }

  strcpy(newNode->string, str);
  newNode->next = NULL;
  newNode->previous = NULL;

  return newNode;
}

void insertAtEnd(struct Node **head, const char *str)
{
  struct Node *newNode = createNode(str);

  if (*head == NULL)
  {
    *head = newNode;
    return;
  }

  struct Node *temp = *head;
  while (temp->next != NULL)
  {
    temp = temp->next;
  }

  temp->next = newNode;
  newNode->previous = temp;
}

void insertAtBegining(struct Node **head, const char *str)
{
  struct Node *newNode = createNode(str);

  if (*head == NULL)
  {
    *head = newNode;
  }

  newNode->next = *head;
  (*head)->previous = newNode;
}

int main()
{
  printf("Hello world");
}