#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char* data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct {
    Node* head;
    int size;
} CircularList;

CircularList* createList();
void destroyList(CircularList* list);
int insertAt(CircularList* list, int position, const char* data);
int printAt(CircularList* list, int position);
int deleteAt(CircularList* list, int position);
void printAll(CircularList* list);
int countSameValues(CircularList* list, const char* value);
int isEmpty(CircularList* list);
int getSize(CircularList* list);

CircularList* createList() {
    CircularList* list = (CircularList*)malloc(sizeof(CircularList));
    
    list->head = NULL;
    list->size = 0;
    return list;
}

void destroyList(CircularList* list) {
    if (list == NULL) return;
    
    Node* current = list->head;
    if (current != NULL) {
        current->prev->next = NULL;

        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp->data);
            free(temp);
        }
    }
    
    free(list);
}

int isEmpty(CircularList* list) {
    return list->size == 0;
}

int getSize(CircularList* list) {
    return list->size;
}

int insertAt(CircularList* list, int position, const char* data) {
    if (list == NULL) {
        printf("Ошибка: Список не инициализирован\n");
        return 0;
    }
    
    if (position < 1 || position > list->size + 1) {
        printf("Ошибка: Позиция %d вне границ. Допустимый диапазон 1-%d\n", position, list->size + 1);
        return 0;
    }

    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Не удалось выделить память\n");
        return 0;
    }

    newNode->data = (char*)malloc(strlen(data) + 1);
    if (newNode->data == NULL) {
        free(newNode);
        printf("Не удалось выделить память\n");
        return 0;
    }
    
    strcpy(newNode->data, data);

    if (isEmpty(list)) {
        newNode->next = newNode;
        newNode->prev = newNode;
        list->head = newNode;
    } else {
        Node* current = list->head;
        for (int i = 1; i < position; i++) {
            current = current->next;
        }

        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;

        if (position == 1) {
            list->head = newNode;
        }
    }
    
    list->size++;
    return 1;
}

int printAt(CircularList* list, int position) {
    if (list == NULL) {
        printf("Ошибка: Список не инициализирован\n");
        return 0;
    }
    
    if (isEmpty(list)) {
        printf("Ошибка: Список пуст\n");
        return 0;
    }
    
    if (position < 1 || position > list->size) {
        printf("Ошибка: Позиция %d вне границ. Допустимый диапазон 1-%d\n", position, list->size);
        return 0;
    }
    
    Node* current = list->head;
    for (int i = 1; i < position; i++) {
        current = current->next;
    }
    
    printf("Элемент в позиции %d: %s\n", position, current->data);
    return 1;
}

int deleteAt(CircularList* list, int position) {
    if (list == NULL) {
        printf("Ошибка: Список не инициализирован\n");
        return 0;
    }
    
    if (isEmpty(list)) {
        printf("Ошибка: Список пуст\n");
        return 0;
    }
    
    if (position < 1 || position > list->size) {
        printf("Ошибка: Позиция %d вне границ. Допустимый диапазон 1-%d\n", position, list->size);
        return 0;
    }
    
    Node* nodeToDelete = list->head;

    for (int i = 1; i < position; i++) {
        nodeToDelete = nodeToDelete->next;
    }

    if (list->size == 1) {
        list->head = NULL;
    } else {
        nodeToDelete->prev->next = nodeToDelete->next;
        nodeToDelete->next->prev = nodeToDelete->prev;

        if (position == 1) {
            list->head = nodeToDelete->next;
        }
    }

    free(nodeToDelete->data);
    free(nodeToDelete);
    
    list->size--;
    return 1;
}

void printAll(CircularList* list) {
    if (list == NULL) {
        printf("Ошибка: Список не инициализирован\n");
        return;
    }
    
    if (isEmpty(list)) {
        printf("Список пуст\n");
        return;
    }
    
    printf("Содержимое списка:\n");
    Node* current = list->head;
    for (int i = 1; i <= list->size; i++) {
        printf("%d: %s\n", i, current->data);
        current = current->next;
    }
}

int countSameValues(CircularList* list, const char* value) {
    if (list == NULL) {
        printf("Ошибка: Список не инициализирован\n");
        return -1;
    }
    
    if (isEmpty(list)) {
        return 0;
    }
    
    int count = 0;
    Node* current = list->head;
    
    for (int i = 0; i < list->size; i++) {
        if (strcmp(current->data, value) == 0) {
            count++;
        }
        current = current->next;
    }
    
    return count;
}

int main() {
    CircularList* list = createList();
    if (list == NULL) {
        printf("Не удалось создать список\n");
        return 1;
    }
    
    int choice;
    int position;
    int result;
    char buffer[1000];
    char value[1000];

    do {
        printf("\nМеню:\n");
        printf("1. Создание пустого списка (инициализация)\n");
        printf("2. Добавление элемента в список по номеру\n");
        printf("3. Печать значения элемента списка с заданным номером\n");
        printf("4. Удаление элемента в списке по номеру\n");
        printf("5. Печать значения элемента с заданным номером\n");
        printf("6. Печать значений всех элементов списка\n");
        printf("7. Подсчет количества в списке элементов с одинаковыми значениями\n");
        printf("0. Выход\n");
        printf("Введите ваш выбор: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка: Неверный ввод\n");
            while (getchar() != '\n');
            continue;
        }
        
        switch (choice) {
            case 1:
                destroyList(list);
                list = createList();
                if (list == NULL) {
                    printf("Не удалось создать список\n");
                    return 1;
                }
                printf("Новый пустой список создан\n");
                break;
                
            case 2:
                printf("Введите позицию (1-%d): ", getSize(list) + 1);
                if (scanf("%d", &position) != 1) {
                    printf("Ошибка: Неверная позиция\n");
                    while (getchar() != '\n');
                    break;
                }
                printf("Введите строковое значение: ");
                scanf("%s", buffer);
                if (insertAt(list, position, buffer)) {
                    printf("Элемент успешно добавлен\n");
                }
                break;
                
            case 3:
            case 5:
                printf("Введите позицию (1-%d): ", getSize(list));
                if (scanf("%d", &position) != 1) {
                    printf("Ошибка: Неверная позиция\n");
                    while (getchar() != '\n');
                    break;
                }
                printAt(list, position);
                break;
                
            case 4:
                printf("Введите позицию (1-%d): ", getSize(list));
                if (scanf("%d", &position) != 1) {
                    printf("Ошибка: Неверная позиция\n");
                    while (getchar() != '\n');
                    break;
                }
                if (deleteAt(list, position)) {
                    printf("Элемент успешно удален\n");
                }
                break;
                
            case 6:
                printAll(list);
                break;
                
            case 7: {
                if (isEmpty(list)) {
                    printf("Список пуст\n");
                    break;
                }

                int* processed = (int*)calloc(list->size, sizeof(int));
                if (processed == NULL) {
                    printf("Ошибка выделения памяти\n");
                    break;
                }
                
                int hasDuplicates = 0;
                
                Node* current = list->head;

                for (int i = 0; i < list->size; i++) {
                    if (processed[i]) {
                        current = current->next;
                        continue;
                    }
                    
                    int count = 1;
                    Node* next = current->next;

                    for (int j = i + 1; j < list->size; j++) {
                        if (processed[j]) continue;
                        
                        if (strcmp(current->data, next->data) == 0) {
                            count++;
                            processed[j] = 1;
                        }
                        next = next->next;
                    }
                    
                    if (count > 1) {
                        if (!hasDuplicates) {
                            printf("Количество элементов с одинаковыми значениями:\n");
                            hasDuplicates = 1;
                        }
                        printf("Значение '%s' встречается %d раз(а)\n", current->data, count);
                    }
                    processed[i] = 1;
                    current = current->next;
                }
                
                if (!hasDuplicates) {
                    printf("Нет одинаковых значений\n");
                }
                
                free(processed);
                break;
            }
                
            case 0:
                printf("Выход...\n");
                break;
                
            default:
                printf("Ошибка: Неверный выбор\n");
        }
    } while (choice != 0);
    
    destroyList(list);
    return 0;
}