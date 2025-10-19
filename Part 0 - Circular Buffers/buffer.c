#include <stdbool.h>
#include <stdio.h>
#include "buffer.h"

/*Initialize the circular buffer by setting the head and tail elements to zero, 
and the values of empty to TRUE and full to FALSE.*/
void AppBuffer_initBuffer( AppBuffer_Buffer *hbuffer )
{
    hbuffer->Head = 0;
    hbuffer->Tail = 0;
    hbuffer->Empty = true;
    hbuffer->Full = false;
}

/*Write a new 8-bit data to the buffer if there is available space; if there is no space, no data will be written. 
Function will determine if the queue is full with the last data written*/
void AppBuffer_writeData( AppBuffer_Buffer *hbuffer, unsigned char data )
{
    /*if the buffer is not full*/
    if (hbuffer->Full == false)
    {
        hbuffer->Buffer[hbuffer->Head] = data; //Add new data value
        printf("New value in the buffer: %d\n", data);

        hbuffer->Head++; // Next Head position

        hbuffer->Empty = false;

        if (hbuffer->Head >= hbuffer->Elements)
        {
            hbuffer->Head = 0;
        }

        if (hbuffer->Head == hbuffer->Tail)
        {
            hbuffer->Full = true;
        }
        
    }
    else
    {
        printf("The buffer is full\n");
        return;
    }
    
}

/*Reads a data from the buffer, the data that is read will no longer exist within the buffer. 
If the buffer is empty, no data will be read, and the value returned by the function will not be valid. 
Function will determine if the queue is empty with the last data read*/
unsigned char AppBuffer_readData( AppBuffer_Buffer *hbuffer )
{
    unsigned char data = 0;

    if (hbuffer->Empty == false)
    {
        data = hbuffer->Buffer[hbuffer->Tail];

        hbuffer->Tail++; // Next Tail position

        hbuffer->Full = false;

        if (hbuffer->Tail >= hbuffer->Elements)
        {
            hbuffer->Tail = 0;
        }

        if (hbuffer->Tail == hbuffer->Head)
        {
            hbuffer->Empty = true;
        }
    }
    else
    {
        printf("The buffer is empty\n");
        return 0;
    }

    return data;

}

/*The function returns one if there are no more elements that can be read from the circular buffer, 
and zero if there is at least one element that can be read. 
It is necessary to use this function before using the read function.*/
unsigned char AppBuffer_isBufferEmpty( AppBuffer_Buffer *hbuffer )
{

    if (hbuffer->Empty)
    {
        return 1;
    }
    else
    {
        return 0;
    }

}