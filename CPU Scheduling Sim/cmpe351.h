#include <unistd.h>


#if !defined(_POSIX_VERSION)
    #error "Non-POSIX compliant OS environment detected. Please compile your code in Linux,MacOS or BSD enviroment"
#endif

using namespace std;

struct Process 
{
    int burst;
    int priority;
    int arrival;
    int waiting;
    bool done;
    Process* next;

    Process(int b, int p, int a) 
    {
        burst = b;
        priority = p;
        arrival = a;
        waiting = 0;
        done = false;
        next = NULL;
    }
};


struct Queue
{

    int id;
    Process* plist;
    Queue* next;

    Queue(int qid) 
    {
        id = qid;
        plist = NULL;
        next = NULL;
    }
};

void append_Process(Process*& head, Process* p) 
{

    if (!head)
    {
        head = p;
        return;
    }
    Process* c = head;
    while (c->next) c = c->next;
    c->next = p;
}

 Queue* Create_Queue(Queue*& qhead, int id) 
 {

    Queue *prev = NULL, *cur = qhead;

    while (cur && cur->id < id) 
    {
        prev = cur;
        cur = cur->next;
    }

    if (cur && cur->id == id)
        return cur;

    Queue* n = new Queue(id);
    n->next = cur;

    if (prev)
        prev->next = n;
    else
        qhead = n;

    return n;
}


Process* clone_Processes(Process* h) 
{

    Process* nh = NULL;
    while (h) 
    {
        append_Process(nh, new Process(h->burst, h->priority, h->arrival));
        h = h->next;
    }
    return nh;
}

bool all_Done(Process* h) 
{

    while (h) 
    {
        if (!h->done) return false;
        h = h->next;
    }
    return true;
}



void FCFS(Process* h, double& avg) 
{

    int time = 0, total = 0, count = 0;

    while (!all_Done(h)) 
    {
        Process* pick = NULL;
        Process* c = h;

        while (c) 
        {
            if (!c->done && c->arrival <= time) 
            {
                if (!pick || c->arrival < pick->arrival)
                    pick = c;
            }
            c = c->next;
        }

        if (!pick) { time++; continue; }

        pick->waiting = time - pick->arrival;
        time += pick->burst;
        pick->done = true;

        total += pick->waiting;
        count++;
    }

    avg = (count == 0) ? 0 : (double)total / count;
    avg = (int)(avg * 100) / 100.0;

}

void SJF(Process* h, double& avg) 
{

    int time = 0, total = 0, count = 0;

    while (!all_Done(h))
     {
        Process* pick = NULL;
        Process* c = h;

        while (c) 
        {
            if (!c->done && c->arrival <= time)
             {
                if (!pick || c->burst < pick->burst)
                    pick = c;
            }
            c = c->next;
        }

        if (!pick) { time++; continue; }

        pick->waiting = time - pick->arrival;
        time += pick->burst;
        pick->done = true;

        total += pick->waiting;
        count++;
    }

   avg = (count == 0) ? 0 : (double)total / count;
   avg = (int)(avg * 100) / 100.0;

}

void Priority(Process* h, double& avg) 
{

    int time = 0, total = 0, count = 0;

    while (!all_Done(h)) 
    {
        Process* pick = NULL;
        Process* c = h;

        while (c) 
        {
            if (!c->done && c->arrival <= time)
             {

                if (!pick || c->priority < pick->priority)
                    pick = c;
            }
            c = c->next;
        }

        if (!pick) { time++; continue; }

        pick->waiting = time - pick->arrival;
        time += pick->burst;
        pick->done = true;

        total += pick->waiting;
        count++;
    }

    avg = (count == 0) ? 0 : (double)total / count;
    avg = (int)(avg * 100) / 100.0;

}



void display(ofstream& out, int qid, int algo, Process* h, double avg) 
{

    out << qid << ":" << algo;
    while (h) 
    {
        out << ":" << h->waiting;
        h = h->next;
    }
    auto format_fixed = [](double value, int precision) -> string 
    {
        bool neg = value < 0.0;
        if (neg) value = -value;

        long long intpart = (long long)value;
        double frac = value - (double)intpart;

        long long scale = 1;
        for (int i = 0; i < precision; ++i) scale *= 10;

        long long frac_scaled = (long long)(frac * (double)scale + 0.5); 
        if (frac_scaled >= scale) 
        {
            intpart += 1;
            frac_scaled -= scale;
        }

        string frac_str = to_string(frac_scaled);
        while ((int)frac_str.length() < precision) frac_str = "0" + frac_str;

        string res = (neg ? "-" : "") + to_string(intpart) + "." + frac_str;
        return res;
    };

    out << ":" << format_fixed(avg, 2) << "\n";
}



