#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
  int data;
  struct Node *next;
};

struct Node *createNode(int data) {
  struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
  newNode->data = data;
  newNode->next = NULL;
  return newNode;
}

void append(struct Node **head, int data) {
  struct Node *newNode = createNode(data);
  if (*head == NULL) {
    *head = newNode;
    return;
  }
  struct Node *temp = *head;
  while (temp->next != NULL) {
    temp = temp->next;
  }
  temp->next = newNode;
}

void list(struct Node **head) {
  struct Node *temp = *head;
  while (temp != NULL) {
    printf("%d ", temp->data);
    temp = temp->next;
  }
}

void freeMemory(struct Node **head) {
  struct Node *temp = *head;
  while (temp != NULL) {
    struct Node *next = temp->next;
    free(temp);
    temp = next;
  }
}

void prepend(struct Node **head, int data) {
  struct Node *newNode = createNode(data);
  if (*head == NULL) {
    *head = newNode;
    return;
  }
  newNode->next = *head;
  *head = newNode;
}

void insert(struct Node **head, int data, int pos) {
  struct Node *newNode = createNode(data);
  if (*head == NULL) {
    *head = newNode;
    return;
  }
  struct Node *temp = *head;
  int i = 0;
  if (pos == 0) {
    prepend(head, data);
    return;
  }
  while (temp->next != NULL && i < pos - 1) {
    temp = temp->next;
    i++;
  }
  if (temp->next == NULL && i == pos - 1) {
    temp->next = newNode;
  } else if (temp->next != NULL) {
    newNode->next = temp->next;
    temp->next = newNode;
  } else {
    printf("ERROR: index is out of bound\n");
  }
}

void print(struct Node **head, int pos) {
  struct Node *temp = *head;
  int i = 0;

  while (temp != NULL && i < pos) {
    temp = temp->next;
    i++;
  }
  if (temp != NULL) {
    printf("%d", temp->data);
  } else {
    printf("ERROR: index out of bound\n");
  }
}

int size(struct Node **head) {
  struct Node *temp = *head;
  int count = 0;
  while (temp != NULL) {
    temp = temp->next;
    count++;
  }
  return count;
}

void delete(struct Node **head, int data, int rep) {
  struct Node *temp = *head;
  int i = 0;
  if (*head == NULL) {
    printf("ERROR: list is empty\n");
    return;
  }
  if (rep < 1) {
    printf("ERROR: invalid number of repetitions\n");
    return;
  }
  if (temp->data == data) {
    *head = temp->next;
    free(temp);
    i++;
  }
  temp = *head;
  while (temp->next->next != NULL && i < rep) {
    if (temp->next->data == data) {
      i++;
      struct Node *next = temp->next->next;
      free(temp->next);
      temp->next = next;
    }
    temp = temp->next;
  }
  if (temp->next->next == NULL && temp->next->data == data && i < rep) {
    struct Node *next = temp->next->next;
    free(temp->next);
    temp->next = next;
  }
  if (i == 0) {
    printf("ERROR: No such data\n");
    return;
  }
}

int main(int argc, char *argv[]) {

  struct Node *head = NULL;
  int opt = 0;
  int data = 0;
  int position = 0;

  while (true) {
    printf("1.Append\n2.List\n3.Prepend\n4.Insert\n5.Print\n6.Size\n7."
           "Delete\n0.Exit\n");
    scanf("%d", &opt);
    switch (opt) {
    case 1:
      printf("data = ");
      scanf("%d", &data);
      append(&head, data);
      printf("\n");
      break;

    case 2:
      list(&head);
      printf("\n");
      break;

    case 3:
      printf("data = ");
      scanf("%d", &data);
      prepend(&head, data);
      printf("\n");
      break;

    case 4:
      printf("data = ");
      scanf("%d", &data);
      printf("position = ");
      scanf("%d", &position);
      insert(&head, data, position);
      printf("\n");
      break;

    case 5:
      printf("position = ");
      scanf("%d", &position);
      print(&head, position);
      printf("\n");
      break;

    case 6:
      printf("%d", size(&head));
      printf("\n");
      break;

    case 7:
      printf("data = ");
      scanf("%d", &data);
      printf("how many times = ");
      scanf("%d", &position);
      // position means reps here
      delete(&head, data, position);
      printf("\n");
      break;

    case 0:
      freeMemory(&head);
      exit(0);
      break;
    }
  }
  return 0;
}
