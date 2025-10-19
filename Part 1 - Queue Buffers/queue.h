#ifndef QUEUE_H
#define QUEUE_H

typedef struct
{
    void        *Buffer;  //pointer to array that store buffer data
    uint32_t    Elements; //number of elements to store (the queue lenght) 
    uint8_t     Size;     //size of the elements to store
    uint8_t     Head;     //variable to signal the next queue space to write 
    uint8_t     Tail;     //variable to signal the next queue space to read
    uint8_t     Empty;    //flag to indicate if the queue is empty
    uint8_t     Full;     //flag to indicate if the queue is full
    //agregar más elementos si se requieren
} QUEUE_HandleTypeDef;

void HIL_QUEUE_InitQueue( QUEUE_HandleTypeDef *hqueue );
uint8_t HIL_QUEUE_WriteData( QUEUE_HandleTypeDef *hqueue, void *data );
uint8_t HIL_QUEUE_ReadData( QUEUE_HandleTypeDef *hqueue, void *data );
uint8_t HIL_QUEUE_IsQueueEmpty( QUEUE_HandleTypeDef *hqueue );
void HIL_QUEUE_FlushQueue( QUEUE_HandleTypeDef *hqueue );

#endif