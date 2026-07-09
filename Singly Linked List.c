#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;

typedef struct Node{
    char name[50];
    i32 am;
    f32 wallet;
    struct Node *next;
}Node;


Node *createNode(const Node *head);
void toLowerString(char *str);
void ReadInt(i32 *value);
void readFloat(f32 *value);
void cleanInput(char *str, int size);
i32 listLength(const Node *head);
Node *insert(Node *head,i32 pos);
Node *deleteNode(Node *head,i32 index);
void display(Node *head);
Node *invertList(Node *head);
i32 isAmTaken(const Node *head, i32 am);



Node *createNode(const Node *head) {
    Node *newNode = malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed \n");
        return NULL;
    }
    newNode->next = NULL;

    printf("Enter AM: ");
    ReadInt(&newNode->am);

    while (isAmTaken(head, newNode->am)) {
        printf("This AM is already in use please enter a different one: ");
        ReadInt(&newNode->am);

        if (newNode->am < 0) {
            free(newNode);
            return NULL;
        }
    }

    do {
        printf("Enter Name: ");
        cleanInput(newNode->name,50);
        if (newNode->name[0] == '\0') printf("Name can't be empty. \n");

    }while (newNode->name [0] == '\0');


    do {
        printf("Enter cost: ");
        readFloat(&newNode->wallet);
        if (newNode->wallet < 0.0) printf("Wallet can't be negative. \n");

    }while (newNode->wallet < 0);


    return newNode;
}

void toLowerString(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}


void ReadInt(i32 *value) {
    char buf[32];
    char *endptr;

    while (1) {
        fgets(buf, sizeof(buf), stdin);
        *value = (i32)strtol(buf, &endptr, 10);
        if (endptr != buf && (*endptr == '\n' || *endptr == '\0' || *endptr == ' ')) {
            break;
        }
        printf("Invalid input! Please enter a number: ");
    }
}

void readFloat(f32 *value) {
    char buf[32];
    char *endptr;

    while (1) {
        fgets(buf, sizeof(buf), stdin);
        *value = strtof(buf, &endptr);

        if (endptr != buf && (*endptr == '\n' || *endptr == '\0' || *endptr == ' ')) {
            break;
        }
        printf("Invalid input! Please enter a number: ");
    }
}

void cleanInput(char *str, int const size ) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = 0;

    if (strchr(str, '\0') == str + size - 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

i32 listLength(const Node *head) {
    i32 count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

Node *insert(Node *head, const i32 pos) {
    Node *current = head;
    Node *temp = createNode(head);
    i32 num;

    if (pos > 0) {
        const i32 len = listLength(head);
        if (pos > len) {
            printf("Warning: position %d exceeds list length %d. inserting at end. \n", pos, len);
        }
    }

    if (temp == NULL) {
        printf("Insert cancelled \n");
        return NULL;
    }


    if (pos == 0) {
        temp->next = head;
        return temp;
    }

    if (pos == -1) {
        if (current == NULL) {
            return temp;
        }

        while (current->next != NULL) {
            current = current->next;
        }
        current->next = temp;
    }

    else if (pos > 0) {
        u16 count = 1;
        while (current->next != NULL && count < pos) {
            current = current->next;
            count++;
        }
        temp->next = current->next;
        current->next = temp;

    }
    else {
        printf("Enter AM: ");
        ReadInt(&num);

        while (current->am != num && current->next != NULL) {
            current = current->next;
        }
        if (current->am != num) {
            printf("Node with am = %d not found \n", num);
            free(temp);
            return head;
        }
        temp->next = current->next;
        current->next = temp;
    }

    return head;

}


Node *deleteNode(Node *head, const i32 index) {
    Node *current = head;
    Node *temp = NULL;
    i32 num;

    if (head == NULL) {
        return NULL;
    }

    if (index > 0) {
        const i32 len = listLength(head);
        if (index > len) {
            printf("Position %d exceeds list length %d. no node deleted. \n", index, len);
            return head;
        }
    }


    if (index == 0) {
        temp = current;
        head = current->next;
        free(temp);
        return head;
    }

    if (index == -1) {
        Node *prev = NULL;
        while (current->next != NULL) {
            prev = current;
            current = current->next;
        }
        if (prev != NULL) {
            prev->next = NULL;
        }
        free(current);
    }
    else if (index > 0) {

        if (index == 1) {
            temp = head;
            head = current->next;
            free(temp);
            return head;
        }

        u16 count = 1;
        while (current->next != NULL && count < index - 1) {
            current = current->next;
            count++;
        }
        temp = current->next;
        current->next = current->next->next;
        free(temp);

        return head;

    }
    else {
        printf("Enter AM of the node you want to delete: ");
        ReadInt(&num);

        Node *prev = NULL;
        while (current->am != num && current->next != NULL) {
            prev = current;
            current = current->next;
        }
        if (current->am != num) {
            printf("Node with am = %d not found \n", num);
            return head;
        }
        if (prev == NULL) {
            head = current->next;
        }
        else {
            prev->next = current->next;
        }
        free(current);
    }

    return head;
}

void display(Node *head) {
    if (head == NULL) {
        printf("list is empty \n");
        return;
    }

    while (head != NULL) {
        printf("Name: %s AM: %d cost: %.2f \n", head->name, head->am, head->wallet);
        head = head->next;
    }
}

Node *invertList(Node *head) {

    if (head == NULL) {
        printf("List is empty \n");
        return NULL;
    }


    Node *current = head;
    Node *prev = NULL;


    while (current != NULL) {
        Node *next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

i32 isAmTaken(const Node *head, const i32 am) {
    while (head != NULL) {
        if (head->am == am) {
            return 1;
        }
        head = head->next;
    }
    return 0;
}

//Ασκήσεις 1,4,5,10

int main() {

    Node *head = NULL;
    Node *currNode = NULL;
    char operation[32];
    i32 operationNum;

    while (1) {
        Node *newNode = malloc(sizeof(Node));

        if (newNode == NULL) {
            printf("Memory allocation failed \n");
            break;
        }
        newNode->next = NULL;

        printf("Enter AM: (-1 to stop): ");
        ReadInt(&newNode->am);


        if (newNode->am < 0) {
            free(newNode);
            break;
        }

        while (isAmTaken(head, newNode->am)) {

            printf("This AM is already in use please enter a different one: ");
            ReadInt(&newNode->am);

            if (newNode->am < 0) {
                free(newNode);
                goto done_building;
            }
        }


        do {
            printf("Enter Name: ");
            cleanInput(newNode->name,50);
            if (newNode->name[0] == '\0') printf("Name can't be empty. \n");

        }while (newNode->name[0] == '\0');
        toLowerString(newNode->name);

        do {
            printf("Enter cost:");
            readFloat(&newNode->wallet);
            if (newNode->wallet < 0.0) printf("Wallet can't be negative. \n");
        }while (newNode->wallet < 0);


        if (head == NULL) {
            head = newNode;
            currNode = head;
        }
        else if (currNode != NULL) {
            currNode->next = newNode;
            currNode = newNode;
        }
    }

    done_building:

    printf("your linked list \n");
    display(head);
    printf("\n");

    if (head == NULL) {
        printf("List is empty \n");
        goto done;
    }


    while (1) {

        printf("Do you want to insert a new node (Y:N): ");
        cleanInput(operation,32);


        if (tolower(operation[0]) != 'y') {
            break;
        }

        printf("Insert at position (0 = before head, N = after position, -1 = end, < -1 = by AM): ");
        ReadInt(&operationNum);
        head = insert(head, operationNum);

    }

    printf("After insertion \n");
    display(head);


    while (1) {

        printf("Do you want to delete a node (Y:N): ");
        cleanInput(operation,32);


        if (tolower(operation[0]) != 'y') {
            break;
        }

        if (head == NULL) {
            printf("List is empty \n");
            break;
        }

        printf("Delete at position (0 = head, -1 = tail, < 0 = by AM): ");
        ReadInt(&operationNum);
        head = deleteNode(head, operationNum);
    }

    printf("After deletion \n");
    display(head);

    printf("\n");

    printf("The same list inverted \n");
    head = invertList(head);
    display(head);

    done:

    return 0;
}