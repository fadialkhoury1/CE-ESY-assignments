#include <stdio.h>
#include <string.h>

#define SIZE 10

typedef struct
{
    char buffer[SIZE];
    int head;
    int tail;
    int count;
} CircularBuffer;

void init(CircularBuffer *cb)
{
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

int isFull(CircularBuffer *cb)
{
    return (cb->count == SIZE);
}

int isEmpty(CircularBuffer *cb)
{
    return (cb->count == 0);
}

void writeBuffer(CircularBuffer *cb, char data)
{
    if (isFull(cb))
    {
        printf("Buffer Overflow!\n");
        return;
    }

    cb->buffer[cb->tail] = data;
    cb->tail = (cb->tail + 1) % SIZE;
    cb->count++;
}

char readBuffer(CircularBuffer *cb)
{
    if (isEmpty(cb))
    {
        printf("Buffer Underflow!\n");
        return '\0';
    }

    char data = cb->buffer[cb->head];
    cb->head = (cb->head + 1) % SIZE;
    cb->count--;

    return data;
}

int main()
{
    CircularBuffer cb;
    init(&cb);

    char name[50];
    char finalText[60];

    printf("Enter your name: ");
    scanf("%s", name);

    strcpy(finalText, name);
    strcat(finalText, "CE-ESY");

    printf("\nText to store in buffer: %s\n", finalText);

    for (int i = 0; i < strlen(finalText); i++)
        writeBuffer(&cb, finalText[i]);

    printf("\nReading from Circular Buffer:\n");
    while (!isEmpty(&cb))
        printf("%c", readBuffer(&cb));

    if (isEmpty(&cb))
        printf("\n\nBuffer is now empty\n");

    return 0;
}