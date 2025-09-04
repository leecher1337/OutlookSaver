#ifndef Thread_H
#define Thread_H

    typedef struct Thread Thread;

    typedef unsigned int (__stdcall * FNTHREADPROC)(Thread *);
    typedef void (__cdecl *FNPARAMCLEANUP)(Thread *);

    typedef struct Thread {
        BOOL (NDAPI *Start)(
            Thread          *This,
            FNTHREADPROC    ThreadProc, 
            LPVOID          pvParam, 
            FNPARAMCLEANUP  ParamCleanup, 
            HANDLE          ThreadEndEvent
            );
        BOOL (NDAPI *Stop)(
            Thread          *This, 
            DWORD           WaitPeriod
            );

        HANDLE              ThreadHandle;
        DWORD               ThreadID;
        LPVOID              ThreadParam;

        FNTHREADPROC        ThreadProc;
        FNPARAMCLEANUP      ParamCleanup;

        HANDLE              SignalEndEvent;
        HANDLE              ThreadEndEvent;

        HWND                ThreadHWND;
    } Thread;

    BOOL
    NDAPI
    Thread_Create(
        Thread      **ppThread
    );

#endif  //  Thread_H

