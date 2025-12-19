#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VERTICES 5

// Node structure for adjacency list
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

// Graph structure
typedef struct {
    Node* adjList[MAX_VERTICES];
    int numVertices;
} Graph;

// Queue for BFS
typedef struct {
    int items[MAX_VERTICES];
    int front, rear;
} Queue;

// Stack for DFS
typedef struct {
    int items[MAX_VERTICES];
    int top;
} Stack;

// Function prototypes
void initGraph(Graph* g, int vertices);
void addEdge(Graph* g, int src, int dest);
void displayGraph(Graph* g);
void displayTable(Graph* g);
void displayEdges(Graph* g);
void DFS(Graph* g, int start, int order);
void DFSUtil(Graph* g, int vertex, int visited[], int* result, int* idx, int order);
void BFS(Graph* g, int start, int order);
int validateInput(char* input);
int getChoice();
void clearInputBuffer();
void freeGraph(Graph* g);

// Queue operations
void initQueue(Queue* q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int value) {
    if (q->front == -1) q->front = 0;
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue* q) {
    int item = q->items[q->front];
    q->front++;
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return item;
}

// Stack operations
void initStack(Stack* s) {
    s->top = -1;
}

int isStackEmpty(Stack* s) {
    return s->top == -1;
}

void push(Stack* s, int value) {
    s->items[++s->top] = value;
}

int pop(Stack* s) {
    return s->items[s->top--];
}

// Initialize graph
void initGraph(Graph* g, int vertices) {
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        g->adjList[i] = NULL;
    }
}

// Add edge to graph
void addEdge(Graph* g, int src, int dest) {
    // Add edge from src to dest
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = g->adjList[src];
    g->adjList[src] = newNode;
    
    // Add edge from dest to src (undirected graph)
    newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = src;
    newNode->next = g->adjList[dest];
    g->adjList[dest] = newNode;
}

// Display adjacency list
void displayGraph(Graph* g) {
    printf("\n=== Adjacency List ===\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%d --> ", i);
        Node* temp = g->adjList[i];
        while (temp) {
            printf("%d", temp->vertex);
            if (temp->next) printf(" --> ");
            temp = temp->next;
        }
        printf("\n");
    }
}

// Display table format
void displayTable(Graph* g) {
    printf("\n=== Table ===\n");
    printf("Vertex | Adjacent Vertices\n");
    printf("-------|------------------\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("   %d   | ", i);
        Node* temp = g->adjList[i];
        while (temp) {
            printf("%d ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Display set of edges
void displayEdges(Graph* g) {
    printf("\n=== Set of Edges ===\n");
    int printed[MAX_VERTICES][MAX_VERTICES] = {0};
    
    for (int i = 0; i < g->numVertices; i++) {
        Node* temp = g->adjList[i];
        while (temp) {
            if (!printed[i][temp->vertex] && !printed[temp->vertex][i]) {
                printf("(%d, %d)\n", i, temp->vertex);
                printed[i][temp->vertex] = 1;
                printed[temp->vertex][i] = 1;
            }
            temp = temp->next;
        }
    }
}

// DFS utility function
void DFSUtil(Graph* g, int vertex, int visited[], int* result, int* idx, int order) {
    visited[vertex] = 1;
    result[(*idx)++] = vertex;
    
    // Create array to store adjacent vertices
    int adj[MAX_VERTICES];
    int count = 0;
    
    Node* temp = g->adjList[vertex];
    while (temp) {
        adj[count++] = temp->vertex;
        temp = temp->next;
    }
    
    // Sort based on order (ascending or descending)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if ((order == 1 && adj[j] > adj[j + 1]) || 
                (order == 2 && adj[j] < adj[j + 1])) {
                int t = adj[j];
                adj[j] = adj[j + 1];
                adj[j + 1] = t;
            }
        }
    }
    
    // Visit adjacent vertices
    for (int i = 0; i < count; i++) {
        if (!visited[adj[i]]) {
            DFSUtil(g, adj[i], visited, result, idx, order);
        }
    }
}

// DFS traversal
void DFS(Graph* g, int start, int order) {
    int visited[MAX_VERTICES] = {0};
    int result[MAX_VERTICES];
    int idx = 0;
    
    DFSUtil(g, start, visited, result, &idx, order);
    
    printf("\nDFS Traversal starting from vertex %d (%s):\n", 
           start, order == 1 ? "Ascending" : "Descending");
    for (int i = 0; i < idx; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");
}

// BFS traversal
void BFS(Graph* g, int start, int order) {
    int visited[MAX_VERTICES] = {0};
    Queue q;
    initQueue(&q);
    
    visited[start] = 1;
    enqueue(&q, start);
    
    printf("\nBFS Traversal starting from vertex %d (%s):\n", 
           start, order == 1 ? "Ascending" : "Descending");
    
    while (!isEmpty(&q)) {
        int current = dequeue(&q);
        printf("%d ", current);
        
        // Create array to store adjacent vertices
        int adj[MAX_VERTICES];
        int count = 0;
        
        Node* temp = g->adjList[current];
        while (temp) {
            adj[count++] = temp->vertex;
            temp = temp->next;
        }
        
        // Sort based on order
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if ((order == 1 && adj[j] > adj[j + 1]) || 
                    (order == 2 && adj[j] < adj[j + 1])) {
                    int t = adj[j];
                    adj[j] = adj[j + 1];
                    adj[j + 1] = t;
                }
            }
        }
        
        // Enqueue adjacent vertices
        for (int i = 0; i < count; i++) {
            if (!visited[adj[i]]) {
                visited[adj[i]] = 1;
                enqueue(&q, adj[i]);
            }
        }
    }
    printf("\n");
}

// Validate input for numeric values
int validateInput(char* input) {
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == '\n') continue;
        if (!isdigit(input[i]) && input[i] != ' ' && input[i] != '-') {
            return 0; // Invalid
        }
    }
    return 1; // Valid
}

// Clear input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Get user choice for error handling
int getChoice() {
    printf("\nOptions:\n");
    printf("1. Try Again\n");
    printf("2. Terminate program\n");
    printf("Enter choice: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        return 2;
    }
    clearInputBuffer();
    return choice;
}

// Free graph memory
void freeGraph(Graph* g) {
    for (int i = 0; i < g->numVertices; i++) {
        Node* temp = g->adjList[i];
        while (temp) {
            Node* toFree = temp;
            temp = temp->next;
            free(toFree);
        }
    }
}

int main() {
    while (1) {
        Graph g;
        int numVertices, numEdges;
        char input[100];
        
        printf("\n========================================\n");
        printf("   GRAPH TRAVERSAL PROGRAM (BFS & DFS)\n");
        printf("========================================\n");
        
        // Get number of vertices
        while (1) {
            printf("\nEnter number of vertices (1-%d): ", MAX_VERTICES);
            fgets(input, sizeof(input), stdin);
            
            if (!validateInput(input)) {
                printf("\n[ERROR] Invalid input! Only numeric values allowed.\n");
                int choice = getChoice();
                if (choice == 2) {
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            
            numVertices = atoi(input);
            
            if (numVertices < 1 || numVertices > MAX_VERTICES) {
                printf("\n[ERROR] Number of vertices must be between 1 and %d!\n", MAX_VERTICES);
                printf("Maximum allowed vertices: %d\n", MAX_VERTICES);
                int choice = getChoice();
                if (choice == 2) {
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            break;
        }
        
        initGraph(&g, numVertices);
        
        // Get number of edges
        while (1) {
            printf("Enter number of edges: ");
            fgets(input, sizeof(input), stdin);
            
            if (!validateInput(input)) {
                printf("\n[ERROR] Invalid input! Only numeric values allowed.\n");
                int choice = getChoice();
                if (choice == 2) {
                    freeGraph(&g);
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            
            numEdges = atoi(input);
            if (numEdges < 0) {
                printf("\n[ERROR] Number of edges cannot be negative!\n");
                int choice = getChoice();
                if (choice == 2) {
                    freeGraph(&g);
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            break;
        }
        
        // Input edges
        printf("\nEnter edges (format: source destination):\n");
        for (int i = 0; i < numEdges; i++) {
            while (1) {
                printf("Edge %d: ", i + 1);
                fgets(input, sizeof(input), stdin);
                
                if (!validateInput(input)) {
                    printf("\n[ERROR] Invalid input! Only numeric values allowed.\n");
                    int choice = getChoice();
                    if (choice == 2) {
                        freeGraph(&g);
                        printf("\nProgram terminated.\n");
                        return 0;
                    }
                    continue;
                }
                
                int src, dest;
                if (sscanf(input, "%d %d", &src, &dest) != 2) {
                    printf("\n[ERROR] Please enter two numbers separated by space!\n");
                    int choice = getChoice();
                    if (choice == 2) {
                        freeGraph(&g);
                        printf("\nProgram terminated.\n");
                        return 0;
                    }
                    continue;
                }
                
                if (src < 0 || src >= numVertices || dest < 0 || dest >= numVertices) {
                    printf("\n[ERROR] Vertex numbers must be between 0 and %d!\n", numVertices - 1);
                    int choice = getChoice();
                    if (choice == 2) {
                        freeGraph(&g);
                        printf("\nProgram terminated.\n");
                        return 0;
                    }
                    continue;
                }
                
                addEdge(&g, src, dest);
                break;
            }
        }
        
        // Display graph
        displayGraph(&g);
        displayTable(&g);
        displayEdges(&g);
        
        // Choose traversal order
        int order;
        while (1) {
            printf("\n=== Choose Traversal Order ===\n");
            printf("1. Ascending\n");
            printf("2. Descending\n");
            printf("Enter choice: ");
            fgets(input, sizeof(input), stdin);
            
            if (!validateInput(input)) {
                printf("\n[ERROR] Invalid input! Only numeric values allowed.\n");
                int choice = getChoice();
                if (choice == 2) {
                    freeGraph(&g);
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            
            order = atoi(input);
            if (order != 1 && order != 2) {
                printf("\n[ERROR] Please enter 1 or 2!\n");
                int choice = getChoice();
                if (choice == 2) {
                    freeGraph(&g);
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            break;
        }
        
        // Get starting vertex
        int startVertex;
        while (1) {
            printf("\nEnter starting vertex (0-%d): ", numVertices - 1);
            fgets(input, sizeof(input), stdin);
            
            if (!validateInput(input)) {
                printf("\n[ERROR] Invalid input! Only numeric values allowed.\n");
                int choice = getChoice();
                if (choice == 2) {
                    freeGraph(&g);
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            
            startVertex = atoi(input);
            if (startVertex < 0 || startVertex >= numVertices) {
                printf("\n[ERROR] Starting vertex must be between 0 and %d!\n", numVertices - 1);
                int choice = getChoice();
                if (choice == 2) {
                    freeGraph(&g);
                    printf("\nProgram terminated.\n");
                    return 0;
                }
                continue;
            }
            break;
        }
        
        // Perform traversals
        printf("\n========================================\n");
        printf("           TRAVERSAL RESULTS\n");
        printf("========================================\n");
        DFS(&g, startVertex, order);
        BFS(&g, startVertex, order);
        
        // Free memory
        freeGraph(&g);
        
        // Ask if user wants to continue
        printf("\n========================================\n");
        printf("Do you want to run the program again?\n");
        printf("1. Yes\n");
        printf("2. No\n");
        printf("Enter choice: ");
        fgets(input, sizeof(input), stdin);
        
        int continueChoice = atoi(input);
        if (continueChoice != 1) {
            printf("\nProgram terminated. Thank you!\n");
            break;
        }
    }
    
    return 0;
}