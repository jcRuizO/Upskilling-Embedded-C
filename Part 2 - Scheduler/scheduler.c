#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "scheduler.h"
#include <time.h>

/*The scheduler needs a time base to provide a tick. 
The clock and the constant CLOCKS_PER_SEC  can be used for such purpose. 
The following function will return the time in milliseconds.*/
long milliseconds( void )
{
    return clock() / ( CLOCKS_PER_SEC / 1000 );
}

/*The function should initialize the hscheduler structure with the values passed as parameters, 
the number of tasks to use, the tick value use a base time, the address of the array of task TCBs,
and the amount of time the scheduler should run. */
void HIL_SCHEDULER_InitScheduler( SCHEDULER_HandleTypeDef *hscheduler, uint8_t numTasks, uint32_t tickValue, Task_TypeDef *taskArr, uint32_t runTime)
{
    hscheduler->tasks   = numTasks;
    hscheduler->tick    = tickValue;
    hscheduler->taskPtr = taskArr;
    hscheduler->timeout = runTime;
    hscheduler->tasksCount = 0;

    for (uint8_t i = 0; i < numTasks; i++)
    {
        hscheduler->taskPtr[i].period   = 0;
        hscheduler->taskPtr[i].elapsed  = 0;
        hscheduler->taskPtr[i].initFunc = NULL;
        hscheduler->taskPtr[i].taskFunc = NULL;

    }
    
}

/*The function will set the task TCB with the following parameters, the address of the function 
to hold the init routine for the given task and the address for the actual routine that will run as the task, 
plus the periodicity in milliseconds of the task to register, if the task does not have an init routine a NULL parameter 
should be accepted by the function, another thing to validate is the Periodicity should not be less than 
the tick value and always be multiple. The function shall return a Task ID which will be a number from 1 to n task registered 
if the operation was a success, otherwise, it will return zero.*/
uint8_t HIL_SCHEDULER_RegisterTask( SCHEDULER_HandleTypeDef *hscheduler, void (*initPtr)(void), void (*taskPtr)(void), uint32_t period )
{
    
    if (hscheduler->tasksCount < hscheduler->tasks)
    {
        if (period >= hscheduler->tick && (period % hscheduler->tick) == 0)
        {
            hscheduler->taskPtr[hscheduler->tasksCount].period = period;
            hscheduler->taskPtr[hscheduler->tasksCount].elapsed = 0;
            hscheduler->taskPtr[hscheduler->tasksCount].initFunc = initPtr;
            hscheduler->taskPtr[hscheduler->tasksCount].taskFunc = taskPtr;
            hscheduler->taskPtr[hscheduler->tasksCount].enable = 0;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
    
    hscheduler->tasksCount++;

    return hscheduler->tasksCount;
}

/*By default after registering a task this will start running within the scheduler, this function can prevent it from being dispatched. 
The second parameter indicates the task to be stopped, which is a number from 1 to n task registered. Number zero is forbidden. 
the function will return a TRUE if the task was stopped otherwise returns FALSE*/
uint8_t HIL_SCHEDULER_StopTask( SCHEDULER_HandleTypeDef *hscheduler, uint8_t task )
{
    if (task != 0)
    {
        if (hscheduler->taskPtr[task - 1].enable != 0) //pointer base 0, tasks base 1
        {
            hscheduler->taskPtr[task - 1].enable = 0;

            return 1;
        }  
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}

/*Once a task is stopped using the function HIL_SCHEDULER_StopTask, it can be active again using this function. 
The second parameter indicates the task to be started, which is a number from 1 to n task registered. 
Number zero is forbidden. the function will return a TRUE if the task was stopped otherwise returns FALSE*/
uint8_t HIL_SCHEDULER_StartTask( SCHEDULER_HandleTypeDef *hscheduler, uint8_t task )
{
    if (task != 0)
    {
        if (hscheduler->taskPtr[task - 1].enable != 1) //pointer base 0, tasks base 1
        {
            hscheduler->taskPtr[task - 1].enable = 1;

            return 1;
        } 
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}

/*The new periodicity shall be a multiple of the tick value otherwise won’t be affected by the new period. 
The second parameter indicates the task to be started, which is a number from 1 to n task registered. Number zero is forbidden. 
the function will return a TRUE if the task was stopped otherwise returns FALSE.*/
uint8_t HIL_SCHEDULER_PeriodTask( SCHEDULER_HandleTypeDef *hscheduler, uint8_t task, uint32_t period )
{
    if (task != 0)
    {
        if (period >= hscheduler->tick && (period % hscheduler->tick) ==0)
        {
            hscheduler->taskPtr[task-1].period = period;

            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}

/*This is the function in charge of running the task init functions one single time and actual run each registered task according 
to their periodicity in an infinite loop, the function will never return at least something wrong happens, 
but this will be considered a malfunction. A timer will need to accomplish this purpose, for practical reasons, 
we can use the clock functions and the milliseconds functions you can see down below */
void HIL_SCHEDULER_StartScheduler( SCHEDULER_HandleTypeDef *hscheduler )
{
    for (uint8_t i = 0; i < hscheduler->tasksCount; i++)
    {
        if (hscheduler->taskPtr[i].enable)
        {
            hscheduler->taskPtr[i].initFunc();
            hscheduler->taskPtr[i].elapsed = 0;
        }
        
    }

    /*get the milliseconds for the first time*/
    long tickstart = milliseconds();
    long startTime = tickstart;

    while (1)
    {
        if (( milliseconds() - tickstart ) >= hscheduler->tick)
        {
            tickstart = milliseconds();
        }

        for (uint8_t i = 0; i < hscheduler->tasksCount; i++)
        {
            hscheduler->taskPtr[i].elapsed += hscheduler->tick;

            if (hscheduler->taskPtr[i].elapsed >= hscheduler->taskPtr[i].period)
            {
                hscheduler->taskPtr[i].taskFunc();
                hscheduler->taskPtr[i].elapsed = 0;
            }
            

        }

        if ((milliseconds() - startTime) >= hscheduler->timeout)
        {
            printf("Scheduler timeout\n");
            break;
        }
        
    }

}



void HIL_SCHEDULER_StartScheduler(SCHEDULER_HandleTypeDef *hscheduler)
{
    // Ejecutar las funciones de inicialización de las tareas habilitadas
    for (uint8_t i = 0; i < hscheduler->tasksCount; i++)
    {
        if (hscheduler->taskPtr[i].enable)
        {
            hscheduler->taskPtr[i].initFunc();
            hscheduler->taskPtr[i].elapsed = 0;
        }
    }

    /* Obtener el tiempo inicial en milisegundos */
    long tickstart = milliseconds();
    long startTime = tickstart;

    while (1)
    {
        /* Solo ejecutar tareas cuando haya pasado un tick */
        if ((milliseconds() - tickstart) >= hscheduler->tick)
        {
            tickstart = milliseconds();

            for (uint8_t i = 0; i < hscheduler->tasksCount; i++)
            {
                if (hscheduler->taskPtr[i].enable)
                {
                    hscheduler->taskPtr[i].elapsed += hscheduler->tick;

                    if (hscheduler->taskPtr[i].elapsed >= hscheduler->taskPtr[i].period)
                    {
                        if (hscheduler->taskPtr[i].taskFunc != NULL)
                        {
                            hscheduler->taskPtr[i].taskFunc();
                        }

                        hscheduler->taskPtr[i].elapsed = 0;
                    }
                }
            }
        }

        /* Verificar timeout */
        if ((milliseconds() - startTime) >= hscheduler->timeout)
        {
            printf("Scheduler timeout\n");
            break;
        }
    }
}