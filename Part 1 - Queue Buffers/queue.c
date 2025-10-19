#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "queue.h"

/*Initializes the queue by setting the head and tail elements to zero, 
and the values of empty to one and full to zero.*/
void HIL_QUEUE_InitQueue( QUEUE_HandleTypeDef *hqueue )
{
    hqueue->Head = 0;
    hqueue->Tail = 0;
    hqueue->Empty = true;
    hqueue->Full = false;
}

/*Copies the information referenced by the empty pointer data to the buffer controlled by queue, 
the number of bytes to copy is indicated by the Size element of the AppQue_Queue type structure, 
if the write is successful the function returns a TRUE, and if not a FALSE. 
This function should determine when the queue is full by the current write operation and 
prevent the writing of a new element when it is.*/
uint8_t HIL_QUEUE_WriteData( QUEUE_HandleTypeDef *hqueue, void *data )
{
    if (hqueue->Full == false)
    {
        //adress = BUFF + (elemento_escribir(size of elemento))
        uint8_t *dest = (uint8_t*)hqueue->Buffer + (hqueue->Head * hqueue->Size);

        memcpy(dest, data, hqueue->Size);

        hqueue->Head++; // Next Head position

        hqueue->Empty = false;

        if (hqueue->Head >= hqueue->Elements)
        {
            hqueue->Head = 0;
        }

        if (hqueue->Head == hqueue->Tail)
        {
            hqueue->Full = true;
        }
        
        return true;
        
    }
    else
    {
        return false;
    }
    
}

/*Reads data from the buffer controlled by queue, the data is copied into the data type 
referenced by the empty pointer data, the number of bytes to copy is indicated by 
the Size element of the AppQue_Queue type structure, if the read is successful the function 
returns a TRUE and otherwise a FALSE. This function should determine when the queue is emptied 
by the current read operation and prevent the reading of a new element when it is.*/
uint8_t HIL_QUEUE_ReadData( QUEUE_HandleTypeDef *hqueue, void *data )
{
    if (hqueue->Empty == false)
    {
        uint8_t *src = (uint8_t*)hqueue->Buffer + (hqueue->Tail * hqueue->Size);

        memcpy(data, src, hqueue->Size);

        hqueue->Tail++; // Next Tail position

        hqueue->Full = false;

        if (hqueue->Tail >= hqueue->Elements)
        {
            hqueue->Tail = 0;
        }

        if (hqueue->Tail == hqueue->Head)
        {
            hqueue->Empty = true;
        }

        return true;
    }
    else
    {
        printf("The buffer is empty\n");
        return false;
    }

}

/*The function returns a one if there are no more elements that can be read from the queue and 
zero if there is at least one element that can be read.*/
uint8_t HIL_QUEUE_IsQueueEmpty( QUEUE_HandleTypeDef *hqueue )
{

    if (hqueue->Empty)
    {
        return 1;
    }
    else
    {
        return 0;
    }

}

/*The function must empty the queue in case it has elements inside it, the information will be discarded*/
void HIL_QUEUE_FlushQueue( QUEUE_HandleTypeDef *hqueue )
{
    /*revisar*/
    HIL_QUEUE_InitQueue(hqueue->Buffer);

}