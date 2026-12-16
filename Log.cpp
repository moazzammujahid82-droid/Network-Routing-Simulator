#ifndef LOG_CPP
#define LOG_CPP

#include "Common.cpp"

struct LogEntry {
    int packetId;
    string status;       
    string message;      
    LogEntry* next;
};

struct PacketLog {
    LogEntry* head;      
    LogEntry* tail;      
};

void logInit(PacketLog &lg) {
    lg.head = nullptr;
    lg.tail = nullptr;
}

void logFree(PacketLog &lg) {
    LogEntry* cur = lg.head;
    while (cur != nullptr) {
        LogEntry* nextEntry = cur->next;
        delete cur;
        cur = nextEntry;
    }
    lg.head = nullptr;
    lg.tail = nullptr;
}

void logAdd(PacketLog &lg, int id, const string &status, const string &msg) {
    LogEntry* e = new LogEntry;
    e->packetId = id;
    e->status = status;
    e->message = msg;
    e->next = nullptr;

    if (lg.tail == nullptr) {     
        lg.head = e;
        lg.tail = e;
    } else {
        lg.tail->next = e;
        lg.tail = e;
    }
}

int logCountStatus(const PacketLog &lg, const string &status) {
    int c = 0;
    for (LogEntry* e = lg.head; e != nullptr; e = e->next) {
        if (e->status == status) {
            c++;
        }
    }
    return c;
}

void logPrint(const PacketLog &lg) {

    if (lg.head == nullptr) {
    
        cout << "  (the log is empty)\n";
        return;
    }
    
    for (LogEntry* e = lg.head; e != nullptr; e = e->next) {
        cout << "  Packet " << setw(2) << e->packetId << "  "
             << left << setw(10) << e->status << right
             << e->message << "\n";
    }
    
    cout << "  Totals: delivered " << logCountStatus(lg, "DELIVERED")
         << ", dropped " << logCountStatus(lg, "DROPPED")
         << ", delayed " << logCountStatus(lg, "DELAYED") << "\n";
}

#endif
