#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

// Структура узла бинарного дерева
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* root = NULL;
int allowDuplicates = 0;

// Создание дерева
struct Node* CreateTree(struct Node* root, struct Node* r, int data) {
    if (r == NULL) {
        r = (struct Node*)malloc(sizeof(struct Node));
        if (r == NULL) {
            printf("Ошибка выделения памяти");
            exit(0);
        }
        r->left = NULL;
        r->right = NULL;
        r->data = data;

        if (root == NULL) return r;
        if (data < root->data)
            root->left = r;
        else
            root->right = r;
        return r;
    }

    // проверка на дубликаты
    if (!allowDuplicates && data == r->data) {
        printf("Элемент %d уже существует в дереве. Пропускаем.\n", data);
        return r;
    }

    if (data < r->data)
        CreateTree(r, r->left, data);
    else
        CreateTree(r, r->right, data);

    return root;
}

// поиска элемента
struct Node* search(struct Node* r, int key) {
    if (r == NULL || r->data == key)
        return r;

    if (key < r->data)
        return search(r->left, key);
    else
        return search(r->right, key);
}

// число вхождений элемента
int countOccurrences(struct Node* r, int key) {
    if (r == NULL)
        return 0;

    int count = 0;
    if (r->data == key)
        count = 1;

    if (key <= r->data)
        count += countOccurrences(r->left, key);
    if (key >= r->data)
        count += countOccurrences(r->right, key);

    return count;
}

//поиск уровней
void findLevels(struct Node* r, int key, int level, int* levels, int* index) {
    if (r == NULL)
        return;

    if (r->data == key) {
        levels[*index] = level;
        (*index)++;
    }

    if (key <= r->data)
        findLevels(r->left, key, level + 1, levels, index);
    if (key >= r->data)
        findLevels(r->right, key, level + 1, levels, index);
}

void print_tree(struct Node* r, int l) {
    if (r == NULL) {
        return;
    }

    print_tree(r->right, l + 1);
    for (int i = 0; i < l; i++) {
        printf("   ");
    }
    printf("%d\n", r->data);
    print_tree(r->left, l + 1);
}

// очистка памяти
void freeTree(struct Node* r) {
    if (r == NULL) return;
    freeTree(r->left);
    freeTree(r->right);
    free(r);
}

int main() {
    setlocale(LC_ALL, "");
    int D, start = 1;
    root = NULL;

    printf("Выберите режим заполнения дерева:\n");
    printf("1 - Заполнить дерево БЕЗ дубликатов\n");
    printf("2 - Заполнить дерево С дубликатами\n");
    printf("Ваш выбор: ");
    scanf("%d", &D);

    if (D == 1) {
        allowDuplicates = 0;
        printf("Режим: БЕЗ дубликатов\n");
    }
    else if (D == 2) {
        allowDuplicates = 1;
        printf("Режим: С дубликатами\n");
    }
    else {
        printf("Неверный выбор. Используется режим БЕЗ дубликатов по умолчанию.\n");
        allowDuplicates = 0;
    }

    printf("\nЧтобы завершить построение дерева, введите отрицательное число\n");

    while (start) {
        printf("Введите число: ");
        scanf("%d", &D);

        if (D < 0) {
            printf("Построение дерева окончено\n\n");
            start = 0;
        }
        else {
            root = CreateTree(root, root, D);
        }
    }

    printf("Дерево:\n");
    print_tree(root, 0);
    printf("\n");

    int searchKey;
    printf("Введите значение для поиска: ");
    scanf("%d", &searchKey);

    struct Node* found = search(root, searchKey);
    if (found != NULL) {
        printf("Элемент %d найден в дереве.\n", searchKey);
    }
    else {
        printf("Элемент %d не найден в дереве.\n", searchKey);
    }

    int countKey;
    printf("Введите значение для подсчета вхождений: ");
    scanf("%d", &countKey);

    int occurrences = countOccurrences(root, countKey);
    printf("Элемент %d встречается в дереве %d раз(а).\n", countKey, occurrences);

    // вывод уровней для дубликатов
    if (allowDuplicates && occurrences > 1) {
        int* levels = (int*)malloc(occurrences * sizeof(int));
        int index = 0;

        findLevels(root, countKey, 0, levels, &index);

        printf("Элемент %d входит в дерево на уровнях: ", countKey);
        for (int i = 0; i < occurrences; i++) {
            printf("%d", levels[i]);
            if (i < occurrences - 1) {
                printf(", ");
            }
        }
        printf("\n");

        free(levels);
    }

    freeTree(root);

    return 0;
}