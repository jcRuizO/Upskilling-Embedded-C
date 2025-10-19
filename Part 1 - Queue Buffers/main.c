#include <stdio.h>
#include <stdint.h>
#include "queue.h"

/*tarea hacer 10 ejercicios con cola de espera*/

#define NEW 1

//Declare the message to be handle by the queue
typedef struct
{
    uint8_t msg;
    uint8_t value; 
} MsgType_Message;

int main( void )
{
    MsgType_Message MsgToWrite;
    MsgType_Message MsgToRead;

    MsgType_Message buffer[ 10u ]; // array of then elements to use as queue memory space
    QUEUE_HandleTypeDef Queue;    // queue control structure 

    Queue.Buffer = (void*)buffer; // Set the buffer var as the own queue buffer
    Queue.Elements = 10u;         // queue lenght, must be the same or less than array buffer size
    Queue.Size = sizeof( MsgType_Message ); // size of the elements to handle
    HIL_QUEUE_InitQueue( &Queue );     // Init queue

    //write a message
    MsgToWrite.msg = NEW;
    MsgToWrite.value = 100u;
    HIL_QUEUE_WriteData( &Queue, &MsgToWrite );
    
    //read all the messages 
    while( HIL_QUEUE_IsQueueEmpty( &Queue ) == 0u )
    {
        HIL_QUEUE_ReadData( &Queue, &MsgToRead );
        printf( "msg read from the queue %d\n", MsgToRead.msg );
        printf( "value read from the queue %d\n", MsgToRead.value );
    }
}