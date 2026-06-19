#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define ALPHABET 256
#define RED   0
#define BLACK 1

// Кольцевая очередь

// Узел односвязного кольцевого списка
typedef struct Node {
    int data;           // поле данных
    struct Node *next;  // указатель на следующий узел
} Node;

// Кольцевая очередь
typedef struct {
    Node *front; // начало (голова)
    Node *rear;  // конец (хвост); rear->next == front
    int size;    // размер
} CircleQueue;

// Инициализация пустой кольцевой очереди
void circle_queue_init(CircleQueue *cq) {
    cq->front = NULL;
    cq->rear = NULL;
    cq->size = 0;
}

// Добавить элемент в конец очереди
// Возвращает 1 при успехе, 0 при ошибке
int cq_enqueue(CircleQueue *cq, int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        printf("Ошибка: не удалось выделить память под узел.\n");
        return 0;
    }
    node->data = value;

    if (cq->rear == NULL) {
        // очередь пуста — узел замыкается сам на себя
        node->next = node;
        cq->front = node;
        cq->rear = node;
    } else {
        // вставляем между хвостом и головой, замыкаем кольцо
        node->next = cq->front;
        cq->rear->next = node;
        cq->rear = node;
    }
    cq->size++;
    return 1;
}

// Удалить элемент из начала очереди
// Записывает значение в *value. Возвращает 1 при успехе, 0, если очередь пуста
int cq_dequeue(CircleQueue *cq, int *value) {
    Node *old_front;

    if (cq->front == NULL) {
        printf("Ошибка: очередь пуста.\n");
        return 0;
    }

    old_front = cq->front;
    *value = old_front->data;

    if (cq->size == 1) {
        // в очереди был один элемент
        cq->front = NULL;
        cq->rear = NULL;
    } else {
        // хвост теперь замыкается на следующий за головой
        cq->front = old_front->next;
        cq->rear->next = cq->front;
    }

    free(old_front);
    cq->size--;
    return 1;
}

// Освободить всю память кольцевой очереди
void cq_free(CircleQueue *cq) {
    Node *cur;
    Node *next;
    int i;

    // очередь пуста
    if (cq->front == NULL) {
        return;
    }

    // нельзя идти до NULL — список кольцевой, используем счётчик
    cur = cq->front;
    for (i = 0; i < cq->size; i++) {
        next = cur->next;
        // освобождаем память
        free(cur);
        // переходим к следующему узлу
        cur = next;
    }
    cq->front = NULL;
    cq->rear = NULL;
    cq->size = 0;
}

// Вывод кольцевой очереди от головы к хвосту
void cq_print(CircleQueue *cq) {
    Node *cur;
    int i;

    // очередь пуста
    if (cq->front == NULL) {
        printf("Пустая очередь.\n");
        return;
    }

    // нельзя идти до NULL — список кольцевой, используем счётчик
    cur = cq->front;
    for (i = 0; i < cq->size; i++) {
        printf("%d ", cur->data);
        cur = cur->next;
    }
    printf("\n");
}

// Читает числа из файла и добавляет их в кольцевую очередь
// Возвращает количество прочитанных чисел, -1 при ошибке
int read_file(char filename[], CircleQueue *cq) {
    // открываем файл на чтение
    FILE *f = fopen(filename, "r");
    // текущее прочитанное число из файла
    int value;
    // количество прочитанных чисел в файле
    int count = 0;

    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл\n");
        return -1;
    }

    // читаем числа, пока не встретим ошибку
    while (fscanf(f, "%d", &value) == 1) {
        // добавляем элемент в конец кольцевой очереди
        if (cq_enqueue(cq, value) == 0) {
            // при ошибке закрываем файл, возвращаем -1
            fclose(f);
            return -1;
        }
        count++;
    }
    // закрываем файл
    fclose(f);

    if (count == 0) {
        printf("Ошибка: файл пуст или не содержит чисел\n");
        return -1;
    }

    printf("Прочитано %d чисел в кольцевую очередь.\n", count);
    return count;
}

// Возвращает указатель на узел по индексу, проходя список от головы
Node *get_node(CircleQueue *cq, int index) {
    // начинаем с головы
    Node *cur = cq->front;
    int i;
    // итерируемся по всей очереди index число раз
    for (i = 0; i < index; i++) {
        cur = cur->next;
    }
    // возвращаем указатель на найденный узел
    return cur;
}

// Сортировка расчёской прямо по очереди, меняет значения внутри узлов
void comb_sort(CircleQueue *cq) {
    // расстояние между сравниваемыми элементами, изначально оно равно размеру очереди
    int gap = cq->size;
    // флаг, который показывает, были ли поменяны местами значения узлов на текущей итерации
    int swapped = 1;
    int i, tmp;
    // создаём указатели на узлы, которые будем сравнивать
    Node *a;
    Node *b;

    // пока расстояние > 1 ИЛИ значения на данной итерации менялись
    while (gap > 1 || swapped == 1) {
        // уменьшаем расстояние на коэффициент — это оптимальное значение для такой сортировки
        gap = (gap * 10) / 13;
        if (gap < 1) {
            gap = 1;
        }

        swapped = 0;
        // сравниваем элементы на расстоянии gap
        for (i = 0; i + gap < cq->size; i++) {
            a = get_node(cq, i);
            b = get_node(cq, i + gap);
            if (a->data > b->data) {
                // записываем в промежуточную переменную данные из a
                tmp = a->data;
                // меняем значения данных в узлах
                a->data = b->data;
                b->data = tmp;
                // обозначаем через флаг, что значения менялись
                swapped = 1;
            }
        }
    }
}

// Функция преобразования кольцевой очереди в строку, состоящую из последовательности чисел
char *cq_to_char(CircleQueue *cq) {
    int size = cq->size;
    // итоговая строка
    char *result = (char *)malloc(size * 12);
    // временный буфер для форматирования одного числа
    char buf[32];
    // начинаем с первого узла в очереди
    Node *cur = cq->front;
    int i;

    result[0] = '\0';
    // нельзя идти до NULL — список кольцевой, используем счётчик
    for (i = 0; i < size; i++) {
        if (i > 0) {
            strcat(result, " ");
        }
        sprintf(buf, "%d", cur->data);
        strcat(result, buf);
        cur = cur->next;
    }
    return result;
}

// Алгоритм Бойера-Мура

// Построение таблицы плохого символа
// bad_char[c] — последняя позиция символа c в образце (-1, если не встречается)
void build_bad_char(const char *pattern, int m, int bad_char[]) {
    int i;
    // по умолчанию — символ в образце не встречается
    for (i = 0; i < ALPHABET; i++) {
        bad_char[i] = -1;
    }
    // записываем последнюю позицию каждого символа образца
    for (i = 0; i < m; i++) {
        bad_char[(unsigned char)pattern[i]] = i;
    }
}

// Построение вспомогательного массива suffix.
// suffix[i] — длина наибольшего суффикса pattern[0..i], совпадающего с суффиксом всего образца
void build_suffix(const char *pattern, int m, int suffix[]) {
    int i, j, k;

    suffix[m - 1] = m;
    for (i = m - 2; i >= 0; i--) {
        j = i;
        k = m - 1;
        while (j >= 0 && pattern[j] == pattern[k]) {
            j--;
            k--;
        }
        suffix[i] = i - j;
    }
}

// Построение таблицы хорошего суффикса
// good_suffix[i] — на сколько сдвинуть образец при несовпадении на позиции i
void build_good_suffix(const char *pattern, int m, int good_suffix[]) {
    int i, j;
    int *suffix = (int *)malloc(m * sizeof(int));

    build_suffix(pattern, m, suffix);

    // по умолчанию — сдвиг на всю длину образца
    for (i = 0; i < m; i++) {
        good_suffix[i] = m;
    }

    // случай 1: префикс образца является суффиксом хорошего суффикса
    j = 0;
    for (i = m - 1; i >= 0; i--) {
        if (suffix[i] == i + 1) {
            while (j < m - 1 - i) {
                if (good_suffix[j] == m) {
                    good_suffix[j] = m - 1 - i;
                }
                j++;
            }
        }
    }

    // случай 2: суффикс встречается внутри образца ещё раз
    for (i = 0; i <= m - 2; i++) {
        good_suffix[m - 1 - suffix[i]] = m - 1 - i;
    }

    free(suffix);
}

// Поиск подстроки в строке методом Бойера-Мура (плохой символ + хороший суффикс).
// Выводит все позиции вхождения.
void boyer_moore_search(const char *text, const char *pattern) {
    int n = strlen(text);
    int m = strlen(pattern);
    int bad_char[ALPHABET];
    int *good_suffix;
    // флаг, нашлась ли хотя бы одна подстрока
    int found = 0;
    int pos, i, shift_bc, shift_gs, shift;

    if (m == 0 || m > n) {
        printf("Подстрока не найдена.\n");
        return;
    }

    good_suffix = (int *)malloc(m * sizeof(int));

    build_bad_char(pattern, m, bad_char);
    build_good_suffix(pattern, m, good_suffix);

    pos = 0;
    // итерируемся по всему тексту пока окно помещается
    while (pos <= n - m) {
        // сравниваем образец с текстом справа налево
        i = m - 1;
        while (i >= 0 && pattern[i] == text[pos + i]) {
            i--;
        }

        if (i < 0) {
            // все символы совпали — вхождение найдено
            printf("Найдено на позиции %d\n", pos);
            found = 1;
            // после совпадения сдвигаемся по таблице хорошего суффикса
            shift = good_suffix[0];
        } else {
            // сдвиг по правилу плохого символа
            shift_bc = i - bad_char[(unsigned char)text[pos + i]];
            if (shift_bc < 1) {
                shift_bc = 1;
            }
            // сдвиг по правилу хорошего суффикса
            shift_gs = good_suffix[i];
            // берём максимум из двух правил
            shift = shift_bc > shift_gs ? shift_bc : shift_gs;
        }
        pos += shift;
    }

    if (found == 0) {
        printf("Подстрока не найдена.\n");
    }

    free(good_suffix);
}

// ---- Красно-чёрное дерево ----

// Узел красно-чёрного дерева
typedef struct RBNode {
    int data;              // ключ
    int color;             // RED или BLACK
    struct RBNode *left;   // левый потомок
    struct RBNode *right;  // правый потомок
    struct RBNode *parent; // родитель
} RBNode;

// Дерево хранит корень и указатель на фиктивный NIL-узел
typedef struct {
    RBNode *root;
    RBNode *nil; // фиктивный чёрный лист, все NULL заменяются на него
} RBTree;

// Инициализация дерева: создаём NIL-узел и назначаем его корнем
void rbt_init(RBTree *t) {
    t->nil = (RBNode *)malloc(sizeof(RBNode));
    t->nil->color = BLACK;
    t->nil->left = NULL;
    t->nil->right = NULL;
    t->nil->parent = NULL;
    t->root = t->nil;
}

// Левое вращение вокруг узла x
void rbt_rotate_left(RBTree *t, RBNode *x) {
    RBNode *y = x->right;
    // левое поддерево y становится правым поддеревом x
    x->right = y->left;
    if (y->left != t->nil) {
        y->left->parent = x;
    }
    // y занимает место x
    y->parent = x->parent;
    if (x->parent == t->nil) {
        t->root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    // x становится левым потомком y
    y->left = x;
    x->parent = y;
}

// Правое вращение вокруг узла y
void rbt_rotate_right(RBTree *t, RBNode *y) {
    RBNode *x = y->left;
    // правое поддерево x становится левым поддеревом y
    y->left = x->right;
    if (x->right != t->nil) {
        x->right->parent = y;
    }
    // x занимает место y
    x->parent = y->parent;
    if (y->parent == t->nil) {
        t->root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    // y становится правым потомком x
    x->right = y;
    y->parent = x;
}

// Восстановление свойств дерева после вставки
void rbt_insert_fixup(RBTree *t, RBNode *z) {
    RBNode *uncle;

    // пока родитель красный — нарушение правила 4
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            uncle = z->parent->parent->right;
            if (uncle->color == RED) {
                // случай 1: дядя красный — перекрашиваем
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    // случай 2: z — правый ребёнок, сводим к случаю 3
                    z = z->parent;
                    rbt_rotate_left(t, z);
                }
                // случай 3: z — левый ребёнок
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rbt_rotate_right(t, z->parent->parent);
            }
        } else {
            // симметричные случаи для правого поддерева
            uncle = z->parent->parent->left;
            if (uncle->color == RED) {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rbt_rotate_right(t, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rbt_rotate_left(t, z->parent->parent);
            }
        }
    }
    // корень всегда чёрный
    t->root->color = BLACK;
}

// Вставка значения в красно-чёрное дерево
void rbt_insert(RBTree *t, int value) {
    RBNode *z = (RBNode *)malloc(sizeof(RBNode));
    RBNode *y = t->nil;
    RBNode *x = t->root;

    z->data = value;
    z->color = RED; // новый узел всегда красный
    z->left = t->nil;
    z->right = t->nil;

    // ищем место вставки как в обычном BST
    while (x != t->nil) {
        y = x;
        if (z->data < x->data) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    z->parent = y;

    if (y == t->nil) {
        t->root = z; // дерево было пустым
    } else if (z->data < y->data) {
        y->left = z;
    } else {
        y->right = z;
    }

    // восстанавливаем свойства красно-чёрного дерева
    rbt_insert_fixup(t, z);
}

// Рекурсивный вывод дерева повёрнутым на 90° (правое поддерево — сверху)
// depth — глубина узла, используется для отступа
void rbt_print_recursive(RBTree *t, RBNode *node, int depth) {
    int i;
    char color_char;

    if (node == t->nil) {
        return;
    }

    // сначала печатаем правое поддерево (оно будет сверху)
    rbt_print_recursive(t, node->right, depth + 1);

    // отступ пропорционален глубине
    for (i = 0; i < depth; i++) {
        printf("        ");
    }

    // цвет узла: К — красный, Ч — чёрный
    color_char = (node->color == RED) ? 'R' : 'B';
    printf("[%d](%c)\n", node->data, color_char);

    // затем левое поддерево (оно будет снизу)
    rbt_print_recursive(t, node->left, depth + 1);
}

// Вывод красно-чёрного дерева в консоль
void rbt_print(RBTree *t) {
    if (t->root == t->nil) {
        printf("(дерево пусто)\n");
        return;
    }
    printf("Структура дерева (правое поддерево сверху, R=red, B=black):\n\n");
    rbt_print_recursive(t, t->root, 0);
}

// Рекурсивное освобождение памяти узлов дерева
void rbt_free_recursive(RBTree *t, RBNode *node) {
    if (node == t->nil) {
        return;
    }
    rbt_free_recursive(t, node->left);
    rbt_free_recursive(t, node->right);
    free(node);
}

// Освобождение всей памяти дерева
void rbt_free(RBTree *t) {
    rbt_free_recursive(t, t->root);
    free(t->nil);
    t->root = NULL;
    t->nil = NULL;
}

// Заполнение красно-чёрного дерева из кольцевой очереди
void cq_to_rbt(CircleQueue *cq, RBTree *t) {
    Node *cur = cq->front;
    int i;
    // нельзя идти до NULL — список кольцевой, используем счётчик
    for (i = 0; i < cq->size; i++) {
        rbt_insert(t, cur->data);
        cur = cur->next;
    }
}

int main() {
    // массив для имени файла
    char filename[256];
    int n;
    // создаём структуру кольцевой очереди
    CircleQueue cq;
    // создаём красно-чёрное дерево
    RBTree rbt;
    char *text;
    int len_text;
    int c;

    SetConsoleOutputCP(65001);

    printf("Введите имя файла: ");
    scanf("%s", filename);

    // инициализируем пустую кольцевую очередь
    circle_queue_init(&cq);

    // читаем числа из файла
    n = read_file(filename, &cq);
    if (n <= 0) {
        // освобождаем память
        cq_free(&cq);
        return 1;
    }

    // сортировка расчёской
    comb_sort(&cq);
    // выводим отсортированную очередь
    cq_print(&cq);

    text = cq_to_char(&cq);
    len_text = strlen(text);

    {
        char pattern[len_text + 1];

        printf("Введите подпоследовательность: ");
        // очищаем буфер ввода после scanf
        while ((c = getchar()) != '\n' && c != EOF);
        fgets(pattern, sizeof(pattern), stdin);
        pattern[strcspn(pattern, "\n")] = '\0';
        boyer_moore_search(text, pattern);
    }

    free(text);

    // записываем отсортированную очередь в красно-чёрное дерево и выводим его
    printf("\n");
    rbt_init(&rbt);
    cq_to_rbt(&cq, &rbt);
    rbt_print(&rbt);

    // освобождаем память
    rbt_free(&rbt);
    cq_free(&cq);
    return 0;
}