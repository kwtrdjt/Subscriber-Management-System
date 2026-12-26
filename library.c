#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "projet.h"

// ==================== SERVICE CATALOG ====================

static const char* SERVICE_CATALOG[] = {
    "Cloud Backup Service",
    "Email Hosting",
    "Technical Support Call",
    "Database Management",
    "Website Monitoring",
    "Security Scan",
    "Code Review Session",
    "Analytics Report",
};

#define CATALOG_SIZE (sizeof(SERVICE_CATALOG) / sizeof(SERVICE_CATALOG[0]))

// ==================== UI HELPER FUNCTIONS ====================

void ClearScreen() {
    #ifdef _WIN32
        system("cls");
    #endif
}

void Pause() {
    printf("\n" COLOR_CYAN "Press Enter to continue..." COLOR_RESET);
    while(getchar() != '\n');
}

void PrintHeader(const char *title) {
    printf("\n");
    for(int i = 0; i < 70; i++) printf("=");
    printf("\n");
    printf(COLOR_BOLD COLOR_MAGENTA "%*s\n", (int)(35 + strlen(title)/2), title);
    for(int i = 0; i < 70; i++) printf("=");
    printf(COLOR_RESET "\n\n");
}

void PrintSuccess(const char *message) {
    printf(COLOR_GREEN "[SUCCESS] %s\n" COLOR_RESET, message);
}

void PrintError(const char *message) {
    printf(COLOR_RED "[ERROR] %s\n" COLOR_RESET, message);
}

void PrintInfo(const char *message) {
    printf(COLOR_BLUE "[INFO] %s\n" COLOR_RESET, message);
}

void DisplayMainMenu() {
    ClearScreen();
    PrintHeader("SUBSCRIBER MANAGEMENT SYSTEM");

    printf(COLOR_BOLD "MAIN MENU - Select an option:\n\n" COLOR_RESET);

    printf(COLOR_GREEN " 1." COLOR_RESET " Create New Clients\n");
    printf(COLOR_GREEN " 2." COLOR_RESET " Display All Clients\n");
    printf(COLOR_GREEN " 3." COLOR_RESET " Modify Client Information\n");
    printf(COLOR_GREEN " 4." COLOR_RESET " Subscribe Client to Premium Service\n");
    printf(COLOR_GREEN " 5." COLOR_RESET " Use Service (Consume Usage Rights)\n");
    printf(COLOR_GREEN " 6." COLOR_RESET " Display Available Services\n");
    printf(COLOR_GREEN " 7." COLOR_RESET " Search Client\n");
    printf(COLOR_RED " 0." COLOR_RESET " Exit\n");

    printf("\n");
    for(int i = 0; i < 50; i++) printf("-");
    printf("\n" COLOR_CYAN "Select an option (0-7): " COLOR_RESET);
}

// ==================== SERVICE CATALOG FUNCTIONS ====================

const char* GetServiceName(int serviceID) {
    if(serviceID < 1 || serviceID > (int)CATALOG_SIZE) {
        return "Unknown Service";
    }
    return SERVICE_CATALOG[serviceID - 1];
}

int GetCatalogSize() {
    return CATALOG_SIZE;
}

void DisplayServiceCatalog() {
    ClearScreen();
    PrintHeader("SERVICE CATALOG");

    printf(COLOR_BOLD "Available Services:\n\n" COLOR_RESET);

    printf(COLOR_BOLD "%-4s %s\n" COLOR_RESET, "ID", "SERVICE NAME");
    for(int i = 0; i < 50; i++) printf("-");
    printf("\n");

    for(int i = 0; i < (int)CATALOG_SIZE; i++) {
        printf(COLOR_CYAN "%2d." COLOR_RESET " %s\n", i + 1, SERVICE_CATALOG[i]);
    }

    printf("\n");
}

// ==================== STACK FUNCTIONS ====================

void InitStack(Stack *s) {
    s->summit = NULL;
}

bool StackEmpty(Stack *s) {
    return (s->summit == NULL);
}

void Push(Stack *s, const char *info) {
    StackNode *newNode = malloc(sizeof(StackNode));
    if(!newNode) {
        PrintError("Memory allocation failed for stack");
        return;
    }

    strncpy(newNode->info, info, MAX_STR - 1);
    newNode->info[MAX_STR - 1] = '\0';
    newNode->next = s->summit;
    s->summit = newNode;
}

bool Pop(Stack *s, char *info) {
    if(StackEmpty(s)) {
        return false;
    }

    StackNode *temp = s->summit;
    if(info) {
        strncpy(info, temp->info, MAX_STR);
    }
    s->summit = temp->next;
    free(temp);
    return true;
}

void FreeStack(Stack *s) {
    char dummy[MAX_STR];
    while(!StackEmpty(s)) {
        Pop(s, dummy);
    }
}

void DisplayStack(Stack *s) {
    if(StackEmpty(s)) {
        printf(COLOR_YELLOW "  Stack is empty\n" COLOR_RESET);
        return;
    }

    StackNode *current = s->summit;
    int count = 1;
    while(current) {
        printf("  %d. %s\n", count++, current->info);
        current = current->next;
    }
}

// ==================== QUEUE FUNCTIONS ====================

void InitQueue(Queue *q) {
    q->head = NULL;
    q->tail = NULL;
}

bool QueueEmpty(Queue *q) {
    return (q->head == NULL);
}

void EnQueue(Queue *q, const char *info) {
    QueueNode *newNode = malloc(sizeof(QueueNode));
    if(!newNode) {
        PrintError("Memory allocation failed for queue");
        return;
    }

    strncpy(newNode->info, info, MAX_STR - 1);
    newNode->info[MAX_STR - 1] = '\0';
    newNode->next = NULL;

    if(QueueEmpty(q)) {
        q->head = newNode;
        q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

bool UnQueue(Queue *q, char *info) {
    if(QueueEmpty(q)) {
        return false;
    }

    QueueNode *temp = q->head;
    if(info) {
        strncpy(info, temp->info, MAX_STR);
    }
    q->head = temp->next;

    if(q->head == NULL) {
        q->tail = NULL;
    }

    free(temp);
    return true;
}

void FreeQueue(Queue *q) {
    char dummy[MAX_STR];
    while(!QueueEmpty(q)) {
        UnQueue(q, dummy);
    }
}

void DisplayQueue(Queue *q) {
    if(QueueEmpty(q)) {
        printf(COLOR_YELLOW "  Queue is empty\n" COLOR_RESET);
        return;
    }

    QueueNode *current = q->head;
    int count = 1;
    while(current) {
        printf("  %d. %s\n", count++, current->info);
        current = current->next;
    }
}

// ==================== CLIENT MANAGEMENT FUNCTIONS ====================

ClientRecord CreateClientRecord(const char *name) {
    ClientRecord client;

    // Initialize basic info
    strncpy(client.name, name, MAX_STR - 1);
    client.name[MAX_STR - 1] = '\0';
    client.accountNumber = 0;  // Will be set when added to database
    client.subscriptionStatus = true;  // Active by default

    // Initialize empty stack and queue
    InitStack(&client.usages_restants);
    InitQueue(&client.achats_en_attente);

    return client;
}

ClientNode* CreateNode(ClientRecord client) {
    ClientNode *newNode = malloc(sizeof(ClientNode));
    if(!newNode) {
        PrintError("Memory allocation failed for client node");
        return NULL;
    }

    newNode->client = client;
    newNode->next = NULL;

    return newNode;
}

void AddClient(ClientDatabase *list, ClientRecord client) {
    // Set auto-generated account number
    client.accountNumber = list->nextAccountNumber++;

    // Create node
    ClientNode *newNode = CreateNode(client);
    if(!newNode) {
        return;
    }

    // Add to linked list (at the end)
    if(list->head == NULL) {
        list->head = newNode;
    } else {
        ClientNode *current = list->head;
        while(current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }

    list->totalClients++;

    printf("\n");
    PrintSuccess("Client added successfully!");
    printf(COLOR_BOLD "  Name: " COLOR_RESET "%s\n", client.name);
    printf(COLOR_BOLD "  Account Number: " COLOR_RESET "%d\n", client.accountNumber);
    printf(COLOR_BOLD "  Status: " COLOR_RESET "%s\n",
           client.subscriptionStatus ? COLOR_GREEN "Active" COLOR_RESET : COLOR_RED "Inactive" COLOR_RESET);
}

void ModifyClientInfo(ClientDatabase *list, int accountNumber, const char *newName) {
    ClientNode *client = SearchClientByNumber(list, accountNumber);

    if(client == NULL) {
        PrintError("Client not found");
        return;
    }

    printf("\n" COLOR_BOLD "Current Information:\n" COLOR_RESET);
    printf("  Name: %s\n", client->client.name);
    printf("  Account Number: %d\n", client->client.accountNumber);

    strncpy(client->client.name, newName, MAX_STR - 1);
    client->client.name[MAX_STR - 1] = '\0';

    printf("\n");
    PrintSuccess("Client information updated!");
    printf(COLOR_BOLD "  New Name: " COLOR_RESET "%s\n", client->client.name);
}

ClientNode* SearchClient(ClientDatabase *list, const char *key) {
    ClientNode *current = list->head;

    while(current != NULL) {
        // Search by name
        if(strcasecmp(current->client.name, key) == 0) {
            return current;
        }

        // Search by account number (if key is numeric)
        char *endptr;
        long accountNum = strtol(key, &endptr, 10);
        if(*endptr == '\0' && current->client.accountNumber == accountNum) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

ClientNode* SearchClientByNumber(ClientDatabase *list, int accountNumber) {
    ClientNode *current = list->head;

    while(current != NULL) {
        if(current->client.accountNumber == accountNumber) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

bool CheckSubscription(ClientDatabase *list, int accountNumber) {
    ClientNode *client = SearchClientByNumber(list, accountNumber);

    if(client == NULL) {
        return false;
    }

    return client->client.subscriptionStatus;
}

// ==================== DATABASE FUNCTIONS ====================

void InitDatabase(ClientDatabase *db) {
    db->head = NULL;
    db->totalClients = 0;
    db->nextAccountNumber = 1000;
}

void DisplayAllClients(ClientDatabase *list) {
    ClearScreen();
    PrintHeader("ALL CLIENTS");

    if(list->head == NULL) {
        PrintInfo("No clients in database");
        return;
    }

    printf(COLOR_BOLD "%-12s %-25s %-15s %-15s %-15s\n" COLOR_RESET,
           "Account #", "Name", "Status", "Usages Left", "Queue Size");
    for(int i = 0; i < 85; i++) printf("-");
    printf("\n");

    ClientNode *current = list->head;
    while(current != NULL) {
        // Count stack items
        int stackCount = 0;
        StackNode *stackCurrent = current->client.usages_restants.summit;
        while(stackCurrent) {
            stackCount++;
            stackCurrent = stackCurrent->next;
        }

        // Count queue items
        int queueCount = 0;
        QueueNode *queueCurrent = current->client.achats_en_attente.head;
        while(queueCurrent) {
            queueCount++;
            queueCurrent = queueCurrent->next;
        }

        printf("%-12d %-25s ",
               current->client.accountNumber,
               current->client.name);

        if(current->client.subscriptionStatus) {
            printf(COLOR_GREEN "%-15s" COLOR_RESET, "Active");
        } else {
            printf(COLOR_RED "%-15s" COLOR_RESET, "Inactive");
        }

        printf("%-15d %-15d\n", stackCount, queueCount);

        current = current->next;
    }

    printf("\n" COLOR_BOLD "Total Clients: %d\n" COLOR_RESET, list->totalClients);
}

void FreeDatabase(ClientDatabase *db) {
    ClientNode *current = db->head;

    while(current != NULL) {
        ClientNode *temp = current;
        current = current->next;

        FreeStack(&temp->client.usages_restants);
        FreeQueue(&temp->client.achats_en_attente);
        free(temp);
    }

    db->head = NULL;
    db->totalClients = 0;
}

// ==================== SERVICE FUNCTIONS ====================

void SubscribeClientToPremiumService(ClientNode *client, int numUsages) {
    if(client == NULL) {
        PrintError("Client not found");
        return;
    }

    ClearScreen();
    PrintHeader("SUBSCRIBE TO PREMIUM SERVICE");

    printf(COLOR_BOLD "Client: " COLOR_RESET "%s (Account #%d)\n\n",
           client->client.name, client->client.accountNumber);

    if(!client->client.subscriptionStatus) {
        PrintError("Client subscription is not active");
        return;
    }

    // Clear existing stack (fresh subscription)
    FreeStack(&client->client.usages_restants);
    InitStack(&client->client.usages_restants);

    // Push N usage rights onto the stack
    for(int i = 0; i < numUsages; i++) {
        char usageInfo[MAX_STR];
        snprintf(usageInfo, MAX_STR, "Usage Right #%d", i + 1);
        Push(&client->client.usages_restants, usageInfo);
    }

    printf("\n");
    PrintSuccess("Client subscribed to premium service!");
    printf(COLOR_BOLD "  Total Usage Rights: " COLOR_RESET "%d\n", numUsages);

    printf("\n" COLOR_BOLD "Current Stack (Usages_Restants):\n" COLOR_RESET);
    DisplayStack(&client->client.usages_restants);
}

void UseService(ClientNode *client) {
    if(client == NULL) {
        PrintError("Client not found");
        return;
    }

    ClearScreen();
    PrintHeader("USE A SERVICE");

    printf(COLOR_BOLD "Client: " COLOR_RESET "%s (Account #%d)\n\n",
           client->client.name, client->client.accountNumber);

    if(!client->client.subscriptionStatus) {
        PrintError("Client subscription is not active");
        return;
    }

    // Check if stack is not empty
    if(StackEmpty(&client->client.usages_restants)) {
        PrintError("Client is not allowed to use this service");
        printf(COLOR_YELLOW "  Reason: No usage rights remaining\n" COLOR_RESET);
        return;
    }

    // Display available services
    DisplayServiceCatalog();

    printf(COLOR_CYAN "Select service ID (1-%d): " COLOR_RESET, GetCatalogSize());
    int serviceID;
    if(scanf("%d", &serviceID) != 1) {
        while(getchar() != '\n');
        PrintError("Invalid input");
        return;
    }
    while(getchar() != '\n');

    if(serviceID < 1 || serviceID > GetCatalogSize()) {
        PrintError("Invalid service ID");
        return;
    }

    const char *serviceName = GetServiceName(serviceID);

    // Pop one usage right from stack
    char usageRight[MAX_STR];
    if(Pop(&client->client.usages_restants, usageRight)) {
        printf("\n");
        PrintSuccess("Client is allowed to use this service!");
        printf(COLOR_BOLD "  Service: " COLOR_RESET "%s\n", serviceName);
        printf(COLOR_BOLD "  Consumed: " COLOR_RESET "%s\n", usageRight);

        // Enqueue the consumed service to the queue
        EnQueue(&client->client.achats_en_attente, serviceName);

        printf("\n");
        PrintInfo("Service added to consumption queue (Achats_En_Attente)");

        // Ask if user wants to consume another usage
        printf("\n" COLOR_CYAN "Do you want to consume another usage? (y/n): " COLOR_RESET);
        char choice;
        scanf(" %c", &choice);
        while(getchar() != '\n');

        if(choice == 'y' || choice == 'Y') {
            if(!StackEmpty(&client->client.usages_restants)) {
                UseService(client);  // Recursive call
            } else {
                PrintError("No more usage rights available");
                printf("\n");
                ProcessConsumedServices(client);
            }
        } else {
            printf("\n");
            ProcessConsumedServices(client);
        }
    }
}

void ProcessConsumedServices(ClientNode *client) {
    if(client == NULL) {
        return;
    }

    if(QueueEmpty(&client->client.achats_en_attente)) {
        PrintInfo("No consumed services to process");
        return;
    }

    ClearScreen();
    PrintHeader("PROCESSING CONSUMED SERVICES");

    printf(COLOR_BOLD "Client: " COLOR_RESET "%s (Account #%d)\n\n",
           client->client.name, client->client.accountNumber);

    PrintInfo("Dequeuing and displaying all consumed services in order:");
    printf("\n" COLOR_BOLD "Services Consumed (in order):\n" COLOR_RESET);

    int count = 1;
    char service[MAX_STR];

    while(UnQueue(&client->client.achats_en_attente, service)) {
        printf(COLOR_GREEN "  %d. %s\n" COLOR_RESET, count++, service);
    }

    printf("\n");
    PrintSuccess("All consumed services have been processed and dequeued!");
}
