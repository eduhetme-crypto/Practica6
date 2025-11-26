#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

#define Item_T int

typedef struct {
    Item_T* data;      // arreglo dinámico
    size_t capacity;   // capacidad máxima
    size_t len;        // número de elementos actuales
    size_t front;      // índice del primer elemento
    size_t rear;       // índice del siguiente espacio libre
} DQueue;

/* Inicialización y destrucción */
DQueue* DQueue_New(size_t capacity) {
    DQueue* q = (DQueue*)malloc(sizeof(DQueue));
    if (!q) return NULL;

    q->data = (Item_T*)malloc(sizeof(Item_T) * capacity);
    if (!q->data) {
        free(q);
        return NULL;
    }

    q->capacity = capacity;
    q->len = 0;
    q->front = 0;
    q->rear = 0;
    return q;
}

void DQueue_Delete(DQueue** pThis) {
    if (pThis && *pThis) {
        free((*pThis)->data);
        free(*pThis);
        *pThis = NULL;
    }
}

/* Estado */
bool DQueue_IsEmpty(DQueue* this) {
    assert(this != NULL);
    return this->len == 0;
}

bool DQueue_IsFull(DQueue* this) {
    assert(this != NULL);
    return this->len == this->capacity;
}

size_t DQueue_Len(DQueue* this) {
    return this->len;
}

/* Operaciones básicas */
void DQueue_InsertFront(DQueue* this, Item_T val) {
    assert(this != NULL);
    if (DQueue_IsFull(this)) {
        printf("Error: Cola llena\n");
        return;
    }
    this->front = (this->front + this->capacity - 1) % this->capacity;
    this->data[this->front] = val;
    this->len++;
}

void DQueue_InsertRear(DQueue* this, Item_T val) {
    assert(this != NULL);
    if (DQueue_IsFull(this)) {
        printf("Error: Cola llena\n");
        return;
    }
    this->data[this->rear] = val;
    this->rear = (this->rear + 1) % this->capacity;
    this->len++;
}

Item_T DQueue_DeleteFront(DQueue* this) {
    assert(this != NULL);
    if (DQueue_IsEmpty(this)) {
        printf("Error: Cola vacía\n");
        return -1;
    }
    Item_T val = this->data[this->front];
    this->front = (this->front + 1) % this->capacity;
    this->len--;
    return val;
}

Item_T DQueue_DeleteRear(DQueue* this) {
    assert(this != NULL);
    if (DQueue_IsEmpty(this)) {
        printf("Error: Cola vacía\n");
        return -1;
    }
    this->rear = (this->rear + this->capacity - 1) % this->capacity;
    Item_T val = this->data[this->rear];
    this->len--;
    return val;
}

/* Peek */
Item_T DQueue_PeekFront(DQueue* this) {
    if (DQueue_IsEmpty(this)) {
        printf("Error: Cola vacía\n");
        return -1;
    }
    return this->data[this->front];
}

Item_T DQueue_PeekRear(DQueue* this) {
    if (DQueue_IsEmpty(this)) {
        printf("Error: Cola vacía\n");
        return -1;
    }
    size_t rearIndex = (this->rear + this->capacity - 1) % this->capacity;
    return this->data[rearIndex];
}

/* Imprimir estado */
void DQueue_Print(DQueue* this) {
    printf("DQueue [len=%zu, front=%zu, rear=%zu]: ",
           this->len, this->front, this->rear);
    for (size_t i = 0; i < this->len; i++) {
        size_t idx = (this->front + i) % this->capacity;
        printf("%d ", this->data[idx]);
    }
    printf("\n");
}

/* Pruebas Paso B3 */
int main() {
    DQueue* dq = DQueue_New(10);

    // 1. insert_front(10)
    DQueue_InsertFront(dq, 10);

    // 2. insert_rear(15), insert_rear(20)
    DQueue_InsertRear(dq, 15);
    DQueue_InsertRear(dq, 20);

    // 3. insert_front(30)
    DQueue_InsertFront(dq, 30);

    // 4. insert_rear(40) → imprime estado
    DQueue_InsertRear(dq, 40);
    DQueue_Print(dq);

    // 5. delete_front() y delete_rear() → imprime estado
    DQueue_DeleteFront(dq);
    DQueue_DeleteRear(dq);
    DQueue_Print(dq);

    // 6. Inserta nuevos valores y comprueba índices
    DQueue_InsertFront(dq, 50);
    DQueue_InsertRear(dq, 60);
    DQueue_InsertFront(dq, 70);
    DQueue_Print(dq);

    DQueue_Delete(&dq);
    return 0;
}