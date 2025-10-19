#ifndef BUFFER_H
#define BUFFER_H

typedef struct
{
    unsigned char *Buffer;
    unsigned long Elements;
    unsigned long Head; // or write
    unsigned long Tail; // or read
    unsigned char Empty;
    unsigned char Full;
    //add more elements if necesary 
} AppBuffer_Buffer;

void AppBuffer_initBuffer( AppBuffer_Buffer *hbuffer );
void AppBuffer_writeData( AppBuffer_Buffer *hbuffer, unsigned char data );
unsigned char AppBuffer_readData( AppBuffer_Buffer *hbuffer );
unsigned char AppBuffer_isBufferEmpty( AppBuffer_Buffer *hbuffer );

#endif