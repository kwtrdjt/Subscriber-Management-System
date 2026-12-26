#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "projet.h"


int main() {
    // Initialize database
    ClientDatabase db;
    InitDatabase(&db);

    // Create sample clients for demonstration
    printf(COLOR_CYAN "Initializing system with sample clients...\n" COLOR_RESET);

    ClientRecord client1 = CreateClientRecord("Meftah Zineb");
    AddClient(&db, client1);

    ClientRecord client2 = CreateClientRecord("Abdelmalek Hiba");
    AddClient(&db, client2);

    ClientRecord client3 = CreateClientRecord("Aychi Yacine");
    AddClient(&db, client3);

    printf("\n");
    Pause();

    // Main program loop
    int choice;

    while(1) {
        DisplayMainMenu();

        // Get user choice
        if(scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            PrintError("Invalid input");
            Pause();
            continue;
        }
        while(getchar() != '\n');

        // Process user choice
        switch(choice) {
            case 1: {  // OPTION 1: Create New Clients
                ClearScreen();
                PrintHeader("CREATE NEW CLIENTS");

                printf(COLOR_CYAN "How many clients do you want to add? " COLOR_RESET);
                int numClients;
                if(scanf("%d", &numClients) != 1 || numClients < 1) {
                    while(getchar() != '\n');
                    PrintError("Invalid number");
                    Pause();
                    break;
                }
                while(getchar() != '\n');

                for(int i = 0; i < numClients; i++) {
                    printf("\n" COLOR_BOLD "Client %d/%d:\n" COLOR_RESET, i + 1, numClients);

                    char name[MAX_STR];
                    printf(COLOR_CYAN "  Enter client name: " COLOR_RESET);
                    fgets(name, MAX_STR, stdin);
                    name[strcspn(name, "\n")] = 0;  // Remove newline

                    if(strlen(name) == 0) {
                        PrintError("Name cannot be empty");
                        i--;  // Retry this client
                        continue;
                    }

                    ClientRecord newClient = CreateClientRecord(name);
                    AddClient(&db, newClient);
                }

                Pause();
                break;
            }

            case 2: {  // OPTION 2: Display All Clients
                DisplayAllClients(&db);
                Pause();
                break;
            }

            case 3: {  // OPTION 3: Modify Client Information
                ClearScreen();
                PrintHeader("MODIFY CLIENT INFORMATION");

                printf(COLOR_CYAN "Enter Client Account Number: " COLOR_RESET);
                int accountNum;
                if(scanf("%d", &accountNum) != 1) {
                    while(getchar() != '\n');
                    PrintError("Invalid input");
                    Pause();
                    break;
                }
                while(getchar() != '\n');

                char newName[MAX_STR];
                printf(COLOR_CYAN "Enter new name: " COLOR_RESET);
                fgets(newName, MAX_STR, stdin);
                newName[strcspn(newName, "\n")] = 0;

                if(strlen(newName) == 0) {
                    PrintError("Name cannot be empty");
                    Pause();
                    break;
                }

                ModifyClientInfo(&db, accountNum, newName);
                Pause();
                break;
            }

            case 4: {  // OPTION 4: Subscribe Client to Premium Service
                ClearScreen();
                PrintHeader("SUBSCRIBE TO PREMIUM SERVICE");

                printf(COLOR_CYAN "Enter Client Account Number: " COLOR_RESET);
                int accountNum;
                if(scanf("%d", &accountNum) != 1) {
                    while(getchar() != '\n');
                    PrintError("Invalid input");
                    Pause();
                    break;
                }
                while(getchar() != '\n');

                ClientNode *client = SearchClientByNumber(&db, accountNum);
                if(client == NULL) {
                    PrintError("Client not found");
                    Pause();
                    break;
                }

                printf(COLOR_CYAN "Enter number of usage rights (N): " COLOR_RESET);
                int numUsages;
                if(scanf("%d", &numUsages) != 1 || numUsages < 1) {
                    while(getchar() != '\n');
                    PrintError("Invalid number");
                    Pause();
                    break;
                }
                while(getchar() != '\n');

                SubscribeClientToPremiumService(client, numUsages);
                Pause();
                break;
            }

            case 5: {  // OPTION 5: Use Service
                ClearScreen();
                PrintHeader("USE A SERVICE");

                printf(COLOR_CYAN "Enter Client Account Number: " COLOR_RESET);
                int accountNum;
                if(scanf("%d", &accountNum) != 1) {
                    while(getchar() != '\n');
                    PrintError("Invalid input");
                    Pause();
                    break;
                }
                while(getchar() != '\n');

                ClientNode *client = SearchClientByNumber(&db, accountNum);
                if(client == NULL) {
                    PrintError("Client not found");
                    Pause();
                    break;
                }

                UseService(client);
                Pause();
                break;
            }

            case 6: {  // OPTION 6: Display Available Services
                DisplayServiceCatalog();
                Pause();
                break;
            }

            case 7: {  // OPTION 7: Search Client
                ClearScreen();
                PrintHeader("SEARCH CLIENT");

                printf(COLOR_CYAN "Enter client name or account number: " COLOR_RESET);
                char searchKey[MAX_STR];
                fgets(searchKey, MAX_STR, stdin);
                searchKey[strcspn(searchKey, "\n")] = 0;

                ClientNode *client = SearchClient(&db, searchKey);

                if(client) {
                    printf("\n");
                    PrintSuccess("Client found!");
                    printf("\n" COLOR_BOLD "Client Information:\n" COLOR_RESET);
                    printf("  Name: %s\n", client->client.name);
                    printf("  Account Number: %d\n", client->client.accountNumber);
                    printf("  Status: %s\n",
                           client->client.subscriptionStatus ?
                           COLOR_GREEN "Active" COLOR_RESET :
                           COLOR_RED "Inactive" COLOR_RESET);

                    // Count stack items
                    int stackCount = 0;
                    StackNode *stackCurrent = client->client.usages_restants.summit;
                    while(stackCurrent) {
                        stackCount++;
                        stackCurrent = stackCurrent->next;
                    }

                    // Count queue items
                    int queueCount = 0;
                    QueueNode *queueCurrent = client->client.achats_en_attente.head;
                    while(queueCurrent) {
                        queueCount++;
                        queueCurrent = queueCurrent->next;
                    }

                    printf("  Remaining Usages: %d\n", stackCount);
                    printf("  Consumed Services: %d\n", queueCount);

                    printf("\n" COLOR_BOLD "Stack (Usages_Restants):\n" COLOR_RESET);
                    DisplayStack(&client->client.usages_restants);

                    printf("\n" COLOR_BOLD "Queue (Achats_En_Attente):\n" COLOR_RESET);
                    DisplayQueue(&client->client.achats_en_attente);
                } else {
                    PrintError("Client not found");
                }

                Pause();
                break;
            }

            case 0: {  // OPTION 0: Exit
                ClearScreen();
                PrintHeader("SYSTEM SHUTDOWN");

                printf(COLOR_BOLD "\nSESSION SUMMARY:\n" COLOR_RESET);
                printf("  Total Clients: %d\n", db.totalClients);

                printf("\n");
                FreeDatabase(&db);
                PrintSuccess("All data cleared successfully");
                printf("\n" COLOR_BOLD "Thank you for using the Subscriber Management System!\n" COLOR_RESET);
                printf("\n");
                return 0;
            }

            default:
                PrintError("Invalid option. Please choose 0-7.");
                Pause();
        }
    }

    return 0;
}
