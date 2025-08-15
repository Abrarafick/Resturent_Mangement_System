#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU 5
#define MAX_TABLES 2
#define MAX_QUEUE 10
#define MAX_STACK 20

// MenuItem struct and array
struct Menu_item {
    char name[50];
    float price; 
};

struct Menu_item menu[MAX_MENU] = {
    {"Burger", 150},
    {"Pizza", 300},
    {"Pasta", 200},
    {"Sandwich", 120},
    {"Coffee", 80}
};

// Order linked list node
struct order {
    int tableNumber;
    char item[50];
    int quantity;
    struct order *next;
};

struct order *orderList = NULL;

// Queue for waiting customers
int customers[MAX_QUEUE];
int front = -1, rear = -1;

// Stack for undo actions
char undo_actions[MAX_STACK][100];
int undo_top = -1;

// Queue functions
int is_queue_full() {
    return ((rear + 1) % MAX_QUEUE == front);
}

int is_queue_empty() {
    return (front == -1);
}

void enqueue(int customer_id) {
    if (is_queue_full()) {
        printf("Waiting line is full!\n");
        return;
    }
    if (is_queue_empty()) {
        front = 0;
        rear = (rear + 1) % MAX_QUEUE;
        customers[rear] = customer_id;
    }
    
}

int dequeue() {
    if (is_queue_empty()) {
        return -1;
    }
    int id = customers[front];
    if (front == rear) {
        front = rear = -1;
    } 
    else {
        front = (front + 1) % MAX_QUEUE;
    }
    return id;
}

// Stack functions 
void push_action(const char *b) {
    if (undo_top == MAX_STACK - 1) {
        printf("Undo stack full!\n");
        return;
    }
    undo_top++;
    strcpy(undo_actions[undo_top], b);
}

// Pop action from stack
void pop_action() {
    if (undo_top == -1) {
        printf("No actions to undo!\n");
        return;
    }
    printf("Undo: %s\n", undo_actions[undo_top]);
    undo_top--;
}

// Order functions
void add_order(int table, const char *item, int a) {
    struct order *newOrder = malloc(sizeof(struct order));
    newOrder->tableNumber = table;
    strcpy(newOrder->item, item);
    newOrder->quantity = a;
    newOrder->next = orderList;
    orderList = newOrder;

    char actionDesc[100];
    sprintf(actionDesc, "Added %d x %s to Table %d", a, item, table);
    push_action(actionDesc);

    printf("Order added successfully!\n");
}

void remove_order(int table) {
    struct order *temp = orderList, *prev = NULL;
    while (temp && temp->tableNumber != table) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp) {
        return;
    }
    if (!prev) {
        orderList = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
}

void display_orders() {
    printf("\n--- Current Orders ---\n");
    struct order *temp = orderList;
    while (temp) {
        printf("Table %d: %d x %s\n", temp->tableNumber, temp->quantity, temp->item);
        temp = temp->next;
    }
    printf("----------------------\n");
}

// Menu display
void show_menu() {
    printf("\n--- Menu ---\n");
    for (int i = 0; i < MAX_MENU; i++)
        printf("%d. %s : %.2f\n", i + 1, menu[i].name, menu[i].price);
    printf("------------\n");
}

// Saving and loading orders to/from file
void save_orders_to_file() {
    FILE *fp = fopen("orders.txt", "w");
    if (!fp) {
        printf("Error saving orders!\n");
        return;
    }
    struct order *temp = orderList;
    while (temp) {
        fprintf(fp, "%d,%s,%d\n", temp->tableNumber, temp->item, temp->quantity);
        temp = temp->next;
    }
    fclose(fp);
}
// taking orders from file
void load_orders_from_file() {
    FILE *fp = fopen("orders.txt", "r");
    if (!fp) {
        printf("No previous orders found.\n");
        return;
    }
    int table, qty;
    char item[50];
    while (fscanf(fp, "%d,%49[^,],%d\n", &table, item, &qty) == 3) {
        add_order(table, item, qty);
    }
    fclose(fp);
    printf("Previous orders loaded.\n");
}

// Main function
int main() {
    int choice;
    int active_tables = 0;
    int customer_id = 1;

    load_orders_from_file();

    while (1) {
        printf("\n--- Restaurant Management System ---\n");
        printf("\n1. Show Menu\n2. Take Order\n3. Modify Order\n4. Undo Last Action\n5. Customer Leaves\n6. Show Orders\n7. Exit\n");
        printf("-------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                show_menu();
                break;
            case 2:
                if (active_tables < MAX_TABLES) {
                    int table, menu_choice, ammount;
                    char item[50];

                    printf("Enter table number (1 or 2): ");
                    scanf("%d", &table);
                    show_menu();
                    printf("Choose item: ");
                    scanf("%d", &menu_choice);
                    printf("Enter quantity: ");
                    scanf("%d", &ammount);

                    strcpy(item, menu[menu_choice - 1].name);
                    add_order(table, item, ammount);
                    active_tables++;
                    save_orders_to_file();
                } else {
                    printf("All tables full! Customer added to waiting line.\n");
                    enqueue(customer_id++);
                }
                break;

            case 3: {
                int table, menu_choice, ammount;
                char item[50];

                printf("Enter table number to modify: ");
                scanf("%d", &table);
                show_menu();
                printf("Choose new item: ");
                scanf("%d", &menu_choice);
                printf("Enter quantity: ");
                scanf("%d", &ammount);

                strcpy(item, menu[menu_choice - 1].name);
                add_order(table, item, ammount);
                save_orders_to_file();
                break;
            }

            case 4:
                pop_action();
                break;

            case 5: {
                int table;
                printf("Enter table number to clear: ");
                scanf("%d", &table);
                remove_order(table);
                active_tables--;
                int next_customer = dequeue();
                if (next_customer != -1) {
                    printf("Customer %d from waiting line, assigned to table %d\n", next_customer, table);
                    active_tables++;
                }
                save_orders_to_file();
                break;
            }

            case 6:
                display_orders();
                break;

            case 7:
                printf("Exiting...\n");
                save_orders_to_file();
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}