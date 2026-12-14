#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 100
#define CUSTOMER_NAME_LENGTH 50
#define INPUT_LENGTH 128

typedef struct {
    int id;
    char customerName[CUSTOMER_NAME_LENGTH + 1];
    int menuIndex;
    int quantity;
} Order;

/*
 * Reads one complete line, retrying if it is too long.
 * 한 줄 전체를 읽으며, 입력이 너무 길면 안전하게 비우고 다시 입력받습니다.
 * Returns 0 only when the input stream has ended.
 */
static int readLine(const char *prompt, char *buffer, size_t bufferSize)
{
    for (;;) {
        size_t length;
        int nextCharacter;

        printf("%s", prompt);
        if (fgets(buffer, (int)bufferSize, stdin) == NULL) {
            return 0;
        }

        length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
            return 1;
        }

        nextCharacter = getchar();
        if (nextCharacter == '\n' || nextCharacter == EOF) {
            return 1;
        }

        while (nextCharacter != '\n' && nextCharacter != EOF) {
            nextCharacter = getchar();
        }
        printf("Input is too long. Please try again.\n");
    }
}

/*
 * Reads an integer within the given range.
 * 지정된 범위의 정수를 읽고, 잘못된 입력은 다시 요청합니다.
 */
static int readIntInRange(const char *prompt, int minimum, int maximum,
                          int *value)
{
    char line[INPUT_LENGTH];

    for (;;) {
        char *end;
        long parsedValue;

        if (!readLine(prompt, line, sizeof(line))) {
            return 0;
        }

        errno = 0;
        parsedValue = strtol(line, &end, 10);
        if (line[0] == '\0' || end == line || errno == ERANGE) {
            printf("Please enter a whole number from %d to %d.\n",
                   minimum, maximum);
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (*end != '\0' || parsedValue < minimum || parsedValue > maximum) {
            printf("Please enter a whole number from %d to %d.\n",
                   minimum, maximum);
            continue;
        }

        *value = (int)parsedValue;
        return 1;
    }
}

/*
 * Displays the available drinks and prices.
 * 주문 가능한 음료와 가격을 출력합니다.
 */
static void showMenu(const char *menuItems[], const int menuPrices[],
                     int menuCount)
{
    int i;

    printf("\n--- Cafe Menu ---\n");
    for (i = 0; i < menuCount; i++) {
        printf("%d. %-18s %d KRW\n", i + 1, menuItems[i], menuPrices[i]);
    }
}

/*
 * Adds one order after validating all user input.
 * 모든 입력을 확인한 뒤 주문 한 건을 추가합니다.
 */
static int addOrder(Order orders[], int *orderCount, int *nextOrderId,
                    const char *menuItems[], const int menuPrices[],
                    int menuCount)
{
    char customerName[CUSTOMER_NAME_LENGTH + 1];
    int menuChoice;
    int quantity;
    int i;

    if (*orderCount >= MAX_ORDERS) {
        printf("The order list is full. Please delete an order first.\n");
        return 1;
    }

    for (;;) {
        if (!readLine("Customer name: ", customerName,
                      sizeof(customerName))) {
            return 0;
        }
        if (customerName[0] != '\0') {
            break;
        }
        printf("Customer name cannot be empty.\n");
    }

    showMenu(menuItems, menuPrices, menuCount);
    if (!readIntInRange("Choose a menu number: ", 1, menuCount,
                        &menuChoice)) {
        return 0;
    }
    if (!readIntInRange("Quantity (1-99): ", 1, 99, &quantity)) {
        return 0;
    }

    orders[*orderCount].id = *nextOrderId;
    for (i = 0; customerName[i] != '\0'; i++) {
        orders[*orderCount].customerName[i] = customerName[i];
    }
    orders[*orderCount].customerName[i] = '\0';
    orders[*orderCount].menuIndex = menuChoice - 1;
    orders[*orderCount].quantity = quantity;

    printf("Order #%d added: %s x %d for %s (%d KRW).\n",
           *nextOrderId, menuItems[menuChoice - 1], quantity, customerName,
           menuPrices[menuChoice - 1] * quantity);
    (*orderCount)++;
    (*nextOrderId)++;
    return 1;
}

/*
 * Prints all current orders, or a helpful message when there are none.
 * 현재 주문을 모두 출력하며, 주문이 없을 때는 안내 메시지를 보여줍니다.
 */
static void viewOrders(const Order orders[], int orderCount,
                       const char *menuItems[], const int menuPrices[])
{
    int i;

    if (orderCount == 0) {
        printf("There are no orders yet.\n");
        return;
    }

    printf("\n--- Current Orders ---\n");
    printf("%-6s %-22s %-18s %-8s %-10s\n",
           "ID", "Customer", "Item", "Quantity", "Total");
    for (i = 0; i < orderCount; i++) {
        int itemIndex = orders[i].menuIndex;
        printf("%-6d %-22s %-18s %-8d %d KRW\n",
               orders[i].id, orders[i].customerName, menuItems[itemIndex],
               orders[i].quantity,
               menuPrices[itemIndex] * orders[i].quantity);
    }
}

/*
 * Finds an order's array position by its unique ID.
 * 고유한 주문 번호를 사용해 배열에서 주문 위치를 찾습니다.
 * Returns -1 if the order does not exist.
 */
static int findOrderIndex(const Order orders[], int orderCount, int orderId)
{
    int i;

    for (i = 0; i < orderCount; i++) {
        if (orders[i].id == orderId) {
            return i;
        }
    }
    return -1;
}

/*
 * Searches for and displays one order by ID.
 * 주문 번호로 주문 한 건을 검색하고 결과를 표시합니다.
 */
static int searchOrder(const Order orders[], int orderCount,
                       const char *menuItems[], const int menuPrices[])
{
    int orderId;
    int index;

    if (!readIntInRange("Enter order ID to search: ", 1, 2147483647,
                        &orderId)) {
        return 0;
    }

    index = findOrderIndex(orders, orderCount, orderId);
    if (index == -1) {
        printf("Order #%d was not found.\n", orderId);
    } else {
        int itemIndex = orders[index].menuIndex;
        printf("Order #%d | Customer: %s | Item: %s | Quantity: %d"
               " | Total: %d KRW\n",
               orders[index].id, orders[index].customerName,
               menuItems[itemIndex], orders[index].quantity,
               menuPrices[itemIndex] * orders[index].quantity);
    }
    return 1;
}

/*
 * Uses scanf for a single confirmation character and drains the rest
 * of that input line so it cannot affect the next prompt.
 * scanf로 확인 문자 하나를 읽고 나머지 입력을 비워 다음 입력에 영향을
 * 주지 않도록 합니다.
 */
static int readConfirmation(char *answer)
{
    int nextCharacter;

    printf("Delete this order? (y/n): ");
    fflush(stdout);
    if (scanf(" %c", answer) != 1) {
        return 0;
    }
    while ((nextCharacter = getchar()) != '\n' && nextCharacter != EOF) {
        /* Discard extra characters on the confirmation line. */
    }
    return 1;
}

/*
 * Deletes an order after confirmation and shifts later array elements.
 * 확인 후 주문을 삭제하고 뒤의 배열 요소를 한 칸씩 이동합니다.
 */
static int deleteOrder(Order orders[], int *orderCount)
{
    int orderId;
    int index;
    char answer;

    if (*orderCount == 0) {
        printf("There are no orders to delete.\n");
        return 1;
    }
    if (!readIntInRange("Enter order ID to delete: ", 1, 2147483647,
                        &orderId)) {
        return 0;
    }

    index = findOrderIndex(orders, *orderCount, orderId);
    if (index == -1) {
        printf("Order #%d was not found.\n", orderId);
        return 1;
    }

    for (;;) {
        if (!readConfirmation(&answer)) {
            return 0;
        }
        answer = (char)tolower((unsigned char)answer);
        if (answer == 'y' || answer == 'n') {
            break;
        }
        printf("Please answer y or n.\n");
    }

    if (answer == 'n') {
        printf("Deletion cancelled.\n");
        return 1;
    }

    for (; index < *orderCount - 1; index++) {
        orders[index] = orders[index + 1];
    }
    (*orderCount)--;
    printf("Order #%d deleted.\n", orderId);
    return 1;
}

/*
 * Calculates order count, drink quantity, and total sales.
 * 주문 수, 음료 수량, 총 매출을 계산합니다.
 */
static void showStatistics(const Order orders[], int orderCount,
                           const int menuPrices[])
{
    int i;
    int totalQuantity = 0;
    int totalSales = 0;

    for (i = 0; i < orderCount; i++) {
        totalQuantity += orders[i].quantity;
        totalSales += menuPrices[orders[i].menuIndex] * orders[i].quantity;
    }

    printf("\n--- Today's Statistics ---\n");
    printf("Number of orders: %d\n", orderCount);
    printf("Drinks ordered:   %d\n", totalQuantity);
    printf("Total sales:      %d KRW\n", totalSales);
}

/*
 * Prints the interactive menu.
 * 대화형 프로그램 메뉴를 출력합니다.
 */
static void showMainMenu(void)
{
    printf("\n=== Cafe Order Management ===\n");
    printf("1. Add an order\n");
    printf("2. View all orders\n");
    printf("3. Search an order by ID\n");
    printf("4. Delete an order\n");
    printf("5. View sales statistics\n");
    printf("0. Exit\n");
}

int main(void)
{
    const char *menuItems[] = {
        "Americano", "Cafe Latte", "Green Tea", "Lemonade", "Hot Chocolate"
    };
    const int menuPrices[] = {3000, 4000, 3500, 4500, 4200};
    const int menuCount = (int)(sizeof(menuPrices) / sizeof(menuPrices[0]));
    Order orders[MAX_ORDERS];
    int orderCount = 0;
    int nextOrderId = 1001;
    int choice;
    int running = 1;

    printf("Welcome to the Cafe Order Management System!\n");

    do {
        showMainMenu();
        if (!readIntInRange("Select an option: ", 0, 5, &choice)) {
            printf("\nInput ended. Exiting the program.\n");
            running = 0;
            continue;
        }

        switch (choice) {
        case 1:
            if (!addOrder(orders, &orderCount, &nextOrderId, menuItems,
                          menuPrices, menuCount)) {
                running = 0;
            }
            break;
        case 2:
            viewOrders(orders, orderCount, menuItems, menuPrices);
            break;
        case 3:
            if (!searchOrder(orders, orderCount, menuItems, menuPrices)) {
                running = 0;
            }
            break;
        case 4:
            if (!deleteOrder(orders, &orderCount)) {
                running = 0;
            }
            break;
        case 5:
            showStatistics(orders, orderCount, menuPrices);
            break;
        case 0:
            running = 0;
            break;
        default:
            /* The range-checking input function prevents this case. */
            printf("Invalid menu option.\n");
            break;
        }
    } while (running);

    printf("Thank you for using the Cafe Order Management System. Goodbye!\n");
    return 0;
}
