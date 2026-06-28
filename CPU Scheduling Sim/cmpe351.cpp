/* This is code developed by <Eyad Al-Moaid> */


#include <iostream>
#include <cstdlib>
#include <fstream>

#include "cmpe351.h"

using namespace std;


int main(int argc, char* argv[])
 {
   if (argc != 3) return 1;

    ifstream in(argv[1]);
    ofstream out(argv[2]);

    if (!in || !out) return 1;

    Queue* qhead = NULL;

    int b, p, a, q;
    char colon;

    while (in >> b >> colon >> p >> colon >> a >> colon >> q)
     {
        Queue* qu = Create_Queue(qhead, q);

        append_Process(qu->plist, new Process(b, p, a));
    }

    Queue* qc = qhead;
    while (qc)
     {
        double avg;
        Process* c;

        c = clone_Processes(qc->plist);
        FCFS(c, avg);
        display(out, qc->id, 1, c, avg);

        c = clone_Processes(qc->plist);
        SJF(c, avg);
        display(out, qc->id, 2, c, avg);

        c = clone_Processes(qc->plist);
        Priority(c, avg);
        display(out, qc->id, 3, c, avg);

        
             qc = qc->next;
    }
    
    return 0;
}