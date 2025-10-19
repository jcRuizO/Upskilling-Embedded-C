#include <stdio.h>
#include "buffer.h"
#include <assert.h>

unsigned char arreglo[200];
AppBuffer_Buffer  CircBuffer;

void test__AppBuffer_initBuffer__buffer_intilization( void );
void test__AppBuffer_writeData__writting_a_single_data( void );
void test__AppBuffer_writeData__filling_the_buffer( void );

int main()
{
    test__AppBuffer_initBuffer__buffer_intilization();
    test__AppBuffer_writeData__writting_a_single_data();
    test__AppBuffer_writeData__filling_the_buffer();
    printf("All tests pass");
    
}

void test__AppBuffer_initBuffer__buffer_intilization( void )
{
    CircBuffer.Buffer = arreglo;
    CircBuffer.Elements = 200u;
    AppBuffer_initBuffer( &CircBuffer );
    /*test cases*/
    assert( CircBuffer.Head == 0 );
    assert( CircBuffer.Tail == 0 );
    assert( CircBuffer.Empty == 1 );
    assert( CircBuffer.Full == 0 );
    /*if program reach up to here all tested passed*/
    printf("test buffer intialization succeed\n");
}

void test__AppBuffer_writeData__writting_a_single_data( void )
{
    CircBuffer.Buffer = arreglo;
    CircBuffer.Elements = 3u;
    AppBuffer_initBuffer( &CircBuffer );
    AppBuffer_writeData( &CircBuffer, 0x23 );
    assert( CircBuffer.Head == 1 ); //test head pointer increment by one
    assert( arreglo[CircBuffer.Head-1] == 0x23 ); //keep in mid is a circular buffer
    assert( AppBuffer_isBufferEmpty( &CircBuffer ) == 0u );
    /*if program reach up to here all tested passed*/
    printf("test writting single data succeed\n");
}

void test__AppBuffer_writeData__filling_the_buffer( void )
{
    CircBuffer.Buffer = arreglo;
    CircBuffer.Elements = 3u;
    AppBuffer_initBuffer( &CircBuffer );
    AppBuffer_writeData( &CircBuffer, 0x23 );  //first element
    AppBuffer_writeData( &CircBuffer, 0x23 );  //second element
    AppBuffer_writeData( &CircBuffer, 0x23 );  //third element
    assert( CircBuffer.Full == 1 );  //test full flag
    assert( CircBuffer.Head == 0 );  //test head pointer roll over back to zero
    /*if program reach up to here all tested passed*/
    printf("test filling the buffer succeed\n");
}