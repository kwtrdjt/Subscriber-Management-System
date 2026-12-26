#ifndef PROJET_H
#define PROJET_H

#include <stdbool.h>

// ==================== CONSTANTS ====================
#define MAX_STR 50

// ANSI color codes for terminal output
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_BLUE    "\033[1;34m"
#define COLOR_MAGENTA "\033[1;35m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_BOLD    "\033[1m"

// ==================== STACK STRUCTURE (Usages_Restants) ====================

// Stack node for storing usage rights information
typedef struct StackNode {
    char info[MAX_STR];  // Usage right information
    struct StackNode *next;
} StackNode;

// Stack structure (chained representation)
typedef struct {
    StackNode *summit;  // Pointer to top of stack
} Stack;

// ==================== QUEUE STRUCTURE (Achats_En_Attente) ====================

// Queue node for storing consumed services/purchases
typedef struct QueueNode {
    char info[MAX_STR];  // Consumed service information
    struct QueueNode *next;
} QueueNode;

// Queue structure (chained representation)
typedef struct {
    QueueNode *head;  // Front pointer
    QueueNode *tail;  // Rear pointer
} Queue;

// ==================== CLIENT RECORD ====================

typedef struct {
    // Required fields
    char name[MAX_STR];
    int accountNumber;
    bool subscriptionStatus;
    Stack usages_restants;       // Stack of remaining usages
    Queue achats_en_attente;     // Queue of consumed services
} ClientRecord;

// ==================== LINKED LIST NODE ====================

typedef struct ClientNode {
    ClientRecord client;
    struct ClientNode *next;
} ClientNode;

// ==================== CLIENT DATABASE (LINKED LIST) ====================

typedef struct {
    ClientNode *head;
    int totalClients;
    int nextAccountNumber;
} ClientDatabase;

// ==================== STACK FUNCTIONS ====================

void InitStack(Stack *s);
bool StackEmpty(Stack *s);
void Push(Stack *s, const char *info);
bool Pop(Stack *s, char *info);
void FreeStack(Stack *s);
void DisplayStack(Stack *s);

// ==================== QUEUE FUNCTIONS ====================

void InitQueue(Queue *q);
bool QueueEmpty(Queue *q);
void EnQueue(Queue *q, const char *info);
bool UnQueue(Queue *q, char *info);
void FreeQueue(Queue *q);
void DisplayQueue(Queue *q);

// ==================== CLIENT MANAGEMENT FUNCTIONS ====================

ClientRecord CreateClientRecord(const char *name);
ClientNode* CreateNode(ClientRecord client);
void AddClient(ClientDatabase *list, ClientRecord client);
void ModifyClientInfo(ClientDatabase *list, int accountNumber, const char *newName);
ClientNode* SearchClient(ClientDatabase *list, const char *key);
ClientNode* SearchClientByNumber(ClientDatabase *list, int accountNumber);
bool CheckSubscription(ClientDatabase *list, int accountNumber);

// ==================== DATABASE FUNCTIONS ====================

void InitDatabase(ClientDatabase *db);
void DisplayAllClients(ClientDatabase *list);
void FreeDatabase(ClientDatabase *db);

// ==================== SERVICE FUNCTIONS ====================

void SubscribeClientToPremiumService(ClientNode *client, int numUsages);
void UseService(ClientNode *client);
void ProcessConsumedServices(ClientNode *client);

// ==================== SERVICE CATALOG ====================

void DisplayServiceCatalog();
const char* GetServiceName(int serviceID);
int GetCatalogSize();

// ==================== UI FUNCTIONS ====================

void ClearScreen();
void Pause();
void PrintHeader(const char *title);
void PrintSuccess(const char *message);
void PrintError(const char *message);
void PrintInfo(const char *message);
void DisplayMainMenu();

#endif
